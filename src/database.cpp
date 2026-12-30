#include "memkv/database.hpp"

#include <algorithm>

#include "memkv/glob.hpp"
#include "memkv/string_utils.hpp"

namespace memkv {

Database::Database(const Clock* clock, size_t max_keys, EvictionPolicy policy)
    : clock_(clock ? clock : &default_clock_), max_keys_(max_keys), policy_(policy) {}

void Database::erase_internal(const std::string& key) {
  data_.erase(key);
  ttl_.remove(key);
  lru_.remove(key);
  lfu_.remove(key);
}

bool Database::drop_if_expired(const std::string& key) {
  if (ttl_.is_expired(key, clock_->now_ms())) {
    erase_internal(key);
    stats_.expired_keys += 1;
    return true;
  }
  return false;
}

void Database::record_access(const std::string& key) {
  lru_.touch(key);
  lfu_.touch(key);
}

void Database::ensure_capacity_for_insert(const std::string& key) {
  if (max_keys_ == 0 || data_.find(key) != data_.end()) return;
  purge_expired();
  while (data_.size() >= max_keys_ && policy_ != EvictionPolicy::NoEviction) {
    std::string victim;
    bool ok = (policy_ == EvictionPolicy::Lru) ? lru_.pop_oldest(victim) : lfu_.pop_least_used(victim);
    if (!ok) break;
    data_.erase(victim);
    ttl_.remove(victim);
    lru_.remove(victim);
    lfu_.remove(victim);
    stats_.evicted_keys += 1;
  }
}

void Database::set(const std::string& key, const std::string& value, int64_t ttl_ms) {
  ensure_capacity_for_insert(key);
  data_[key] = Value::make_string(value);
  if (ttl_ms > 0) ttl_.set_expiry(key, clock_->now_ms() + ttl_ms);
  else ttl_.remove(key);
  record_access(key);
}

bool Database::setnx(const std::string& key, const std::string& value) {
  drop_if_expired(key);
  if (data_.find(key) != data_.end()) return false;
  set(key, value);
  return true;
}

bool Database::get(const std::string& key, std::string& out) {
  drop_if_expired(key);
  auto it = data_.find(key);
  if (it == data_.end() || it->second.type != ValueType::String) {
    stats_.keyspace_misses += 1;
    return false;
  }
  record_access(key);
  stats_.keyspace_hits += 1;
  out = it->second.str;
  return true;
}

bool Database::del(const std::string& key) {
  drop_if_expired(key);
  if (data_.find(key) == data_.end()) return false;
  erase_internal(key);
  return true;
}

bool Database::exists(const std::string& key) {
  drop_if_expired(key);
  return data_.find(key) != data_.end();
}

bool Database::expire(const std::string& key, int64_t ttl_ms) {
  drop_if_expired(key);
  if (data_.find(key) == data_.end()) return false;
  ttl_.set_expiry(key, clock_->now_ms() + ttl_ms);
  return true;
}

int64_t Database::ttl_seconds(const std::string& key) {
  drop_if_expired(key);
  if (data_.find(key) == data_.end()) return -2;
  if (!ttl_.has_expiry(key)) return -1;
  int64_t rem = ttl_.expiry_of(key) - clock_->now_ms();
  return rem <= 0 ? 0 : (rem + 999) / 1000;
}

bool Database::persist(const std::string& key) {
  drop_if_expired(key);
  if (data_.find(key) == data_.end() || !ttl_.has_expiry(key)) return false;
  ttl_.remove(key);
  return true;
}

std::string Database::type_of(const std::string& key) {
  drop_if_expired(key);
  auto it = data_.find(key);
  return it == data_.end() ? "none" : value_type_name(it->second.type);
}

bool Database::rename(const std::string& old_key, const std::string& new_key, Status& status) {
  drop_if_expired(old_key);
  auto it = data_.find(old_key);
  if (it == data_.end()) {
    status = Status::err(StatusCode::NotFound, "no such key");
    return false;
  }
  Value val = it->second;
  bool has_exp = ttl_.has_expiry(old_key);
  int64_t exp_at = ttl_.expiry_of(old_key);
  erase_internal(old_key);
  data_[new_key] = val;
  if (has_exp) ttl_.set_expiry(new_key, exp_at);
  record_access(new_key);
  status = Status::ok();
  return true;
}

bool Database::incr_by(const std::string& key, int64_t delta, int64_t& out, Status& status) {
  drop_if_expired(key);
  int64_t cur = 0;
  auto it = data_.find(key);
  if (it != data_.end()) {
    if (it->second.type != ValueType::String) {
      status = Status::err(StatusCode::WrongType, "WRONGTYPE");
      return false;
    }
    if (!strutil::parse_i64(it->second.str, cur)) {
      status = Status::err(StatusCode::InvalidArgument, "value is not an integer");
      return false;
    }
  }
  cur += delta;
  set(key, std::to_string(cur));
  out = cur;
  status = Status::ok();
  return true;
}

size_t Database::append_str(const std::string& key, const std::string& suffix, Status& status) {
  drop_if_expired(key);
  auto it = data_.find(key);
  if (it == data_.end()) {
    set(key, suffix);
    status = Status::ok();
    return suffix.size();
  }
  if (it->second.type != ValueType::String) {
    status = Status::err(StatusCode::WrongType, "WRONGTYPE");
    return 0;
  }
  it->second.str += suffix;
  record_access(key);
  status = Status::ok();
  return it->second.str.size();
}

std::vector<std::string> Database::keys(const std::string& pattern) {
  purge_expired();
  std::vector<std::string> out;
  for (const auto& kv : data_) {
    if (glob_match(pattern, kv.first)) out.push_back(kv.first);
  }
  std::sort(out.begin(), out.end());
  return out;
}

size_t Database::purge_expired() {
  auto expired = ttl_.pop_expired(clock_->now_ms());
  size_t count = 0;
  for (const auto& k : expired) {
    if (data_.erase(k) > 0) {
      lru_.remove(k);
      lfu_.remove(k);
      stats_.expired_keys += 1;
      ++count;
    }
  }
  return count;
}

void Database::flush() {
  data_.clear();
  while (true) {
    std::string tmp;
    if (!lru_.pop_oldest(tmp)) break;
  }
  while (true) {
    std::string tmp;
    if (!lfu_.pop_least_used(tmp)) break;
  }
  ttl_.pop_expired(INT64_MAX);
}

size_t Database::db_size() {
  purge_expired();
  return data_.size();
}

size_t Database::approx_memory_bytes() const {
  size_t total = 0;
  for (const auto& kv : data_) total += kv.first.size() + kv.second.approx_bytes();
  return total;
}

size_t Database::lpush(const std::string& key, const std::string& val, Status& status) {
  drop_if_expired(key);
  auto it = data_.find(key);
  if (it == data_.end()) {
    ensure_capacity_for_insert(key);
    data_[key] = Value::make_list();
    it = data_.find(key);
  } else if (it->second.type != ValueType::List) {
    status = Status::err(StatusCode::WrongType, "WRONGTYPE");
    return 0;
  }
  it->second.list.push_front(val);
  record_access(key);
  status = Status::ok();
  return it->second.list.size();
}

size_t Database::rpush(const std::string& key, const std::string& val, Status& status) {
  drop_if_expired(key);
  auto it = data_.find(key);
  if (it == data_.end()) {
    ensure_capacity_for_insert(key);
    data_[key] = Value::make_list();
    it = data_.find(key);
  } else if (it->second.type != ValueType::List) {
    status = Status::err(StatusCode::WrongType, "WRONGTYPE");
    return 0;
  }
  it->second.list.push_back(val);
  record_access(key);
  status = Status::ok();
  return it->second.list.size();
}

bool Database::lpop(const std::string& key, std::string& out, Status& status) {
  drop_if_expired(key);
  auto it = data_.find(key);
  if (it == data_.end()) { status = Status::ok(); return false; }
  if (it->second.type != ValueType::List) { status = Status::err(StatusCode::WrongType, "WRONGTYPE"); return false; }
  if (it->second.list.empty()) { status = Status::ok(); return false; }
  out = it->second.list.front();
  it->second.list.pop_front();
  if (it->second.list.empty()) erase_internal(key);
  status = Status::ok();
  return true;
}

bool Database::rpop(const std::string& key, std::string& out, Status& status) {
  drop_if_expired(key);
  auto it = data_.find(key);
  if (it == data_.end()) { status = Status::ok(); return false; }
  if (it->second.type != ValueType::List) { status = Status::err(StatusCode::WrongType, "WRONGTYPE"); return false; }
  if (it->second.list.empty()) { status = Status::ok(); return false; }
  out = it->second.list.back();
  it->second.list.pop_back();
  if (it->second.list.empty()) erase_internal(key);
  status = Status::ok();
  return true;
}

std::vector<std::string> Database::lrange(const std::string& key, int64_t start, int64_t stop, Status& status) {
  drop_if_expired(key);
  auto it = data_.find(key);
  status = Status::ok();
  if (it == data_.end()) return {};
  if (it->second.type != ValueType::List) { status = Status::err(StatusCode::WrongType, "WRONGTYPE"); return {}; }
  const auto& dq = it->second.list;
  int64_t n = static_cast<int64_t>(dq.size());
  if (start < 0) start = n + start;
  if (stop < 0) stop = n + stop;
  if (start < 0) start = 0;
  if (stop >= n) stop = n - 1;
  if (start > stop || n == 0) return {};
  std::vector<std::string> out;
  for (int64_t i = start; i <= stop; ++i) out.push_back(dq[static_cast<size_t>(i)]);
  return out;
}

size_t Database::llen(const std::string& key, Status& status) {
  drop_if_expired(key);
  status = Status::ok();
  auto it = data_.find(key);
  if (it == data_.end()) return 0;
  if (it->second.type != ValueType::List) { status = Status::err(StatusCode::WrongType, "WRONGTYPE"); return 0; }
  return it->second.list.size();
}

bool Database::hset(const std::string& key, const std::string& field, const std::string& val, Status& status) {
  drop_if_expired(key);
  auto it = data_.find(key);
  if (it == data_.end()) {
    ensure_capacity_for_insert(key);
    data_[key] = Value::make_hash();
    it = data_.find(key);
  } else if (it->second.type != ValueType::Hash) {
    status = Status::err(StatusCode::WrongType, "WRONGTYPE");
    return false;
  }
  bool added = it->second.hash.find(field) == it->second.hash.end();
  it->second.hash[field] = val;
  record_access(key);
  status = Status::ok();
  return added;
}

bool Database::hget(const std::string& key, const std::string& field, std::string& out, Status& status) {
  drop_if_expired(key);
  status = Status::ok();
  auto it = data_.find(key);
  if (it == data_.end()) return false;
  if (it->second.type != ValueType::Hash) { status = Status::err(StatusCode::WrongType, "WRONGTYPE"); return false; }
  auto fit = it->second.hash.find(field);
  if (fit == it->second.hash.end()) return false;
  out = fit->second;
  return true;
}

bool Database::hdel(const std::string& key, const std::string& field, Status& status) {
  drop_if_expired(key);
  status = Status::ok();
  auto it = data_.find(key);
  if (it == data_.end()) return false;
  if (it->second.type != ValueType::Hash) { status = Status::err(StatusCode::WrongType, "WRONGTYPE"); return false; }
  return it->second.hash.erase(field) > 0;
}

std::vector<std::pair<std::string, std::string>> Database::hgetall(const std::string& key, Status& status) {
  drop_if_expired(key);
  status = Status::ok();
  auto it = data_.find(key);
  if (it == data_.end()) return {};
  if (it->second.type != ValueType::Hash) { status = Status::err(StatusCode::WrongType, "WRONGTYPE"); return {}; }
  std::vector<std::pair<std::string, std::string>> out(it->second.hash.begin(), it->second.hash.end());
  std::sort(out.begin(), out.end());
  return out;
}

size_t Database::hlen(const std::string& key, Status& status) {
  drop_if_expired(key);
  status = Status::ok();
  auto it = data_.find(key);
  if (it == data_.end()) return 0;
  if (it->second.type != ValueType::Hash) { status = Status::err(StatusCode::WrongType, "WRONGTYPE"); return 0; }
  return it->second.hash.size();
}

bool Database::sadd(const std::string& key, const std::string& member, Status& status) {
  drop_if_expired(key);
  auto it = data_.find(key);
  if (it == data_.end()) {
    ensure_capacity_for_insert(key);
    data_[key] = Value::make_set();
    it = data_.find(key);
  } else if (it->second.type != ValueType::Set) {
    status = Status::err(StatusCode::WrongType, "WRONGTYPE");
    return false;
  }
  status = Status::ok();
  record_access(key);
  return it->second.set.insert(member).second;
}

bool Database::srem(const std::string& key, const std::string& member, Status& status) {
  drop_if_expired(key);
  status = Status::ok();
  auto it = data_.find(key);
  if (it == data_.end()) return false;
  if (it->second.type != ValueType::Set) { status = Status::err(StatusCode::WrongType, "WRONGTYPE"); return false; }
  return it->second.set.erase(member) > 0;
}

bool Database::sismember(const std::string& key, const std::string& member, Status& status) {
  drop_if_expired(key);
  status = Status::ok();
  auto it = data_.find(key);
  if (it == data_.end()) return false;
  if (it->second.type != ValueType::Set) { status = Status::err(StatusCode::WrongType, "WRONGTYPE"); return false; }
  return it->second.set.find(member) != it->second.set.end();
}

std::vector<std::string> Database::smembers(const std::string& key, Status& status) {
  drop_if_expired(key);
  status = Status::ok();
  auto it = data_.find(key);
  if (it == data_.end()) return {};
  if (it->second.type != ValueType::Set) { status = Status::err(StatusCode::WrongType, "WRONGTYPE"); return {}; }
  std::vector<std::string> out(it->second.set.begin(), it->second.set.end());
  std::sort(out.begin(), out.end());
  return out;
}

size_t Database::scard(const std::string& key, Status& status) {
  drop_if_expired(key);
  status = Status::ok();
  auto it = data_.find(key);
  if (it == data_.end()) return 0;
  if (it->second.type != ValueType::Set) { status = Status::err(StatusCode::WrongType, "WRONGTYPE"); return 0; }
  return it->second.set.size();
}

bool Database::zadd(const std::string& key, double score, const std::string& member, Status& status) {
  drop_if_expired(key);
  auto it = data_.find(key);
  if (it == data_.end()) {
    ensure_capacity_for_insert(key);
    data_[key] = Value::make_zset();
    it = data_.find(key);
  } else if (it->second.type != ValueType::SortedSet) {
    status = Status::err(StatusCode::WrongType, "WRONGTYPE");
    return false;
  }
  status = Status::ok();
  record_access(key);
  return it->second.zset.add(member, score);
}

bool Database::zrem(const std::string& key, const std::string& member, Status& status) {
  drop_if_expired(key);
  status = Status::ok();
  auto it = data_.find(key);
  if (it == data_.end()) return false;
  if (it->second.type != ValueType::SortedSet) { status = Status::err(StatusCode::WrongType, "WRONGTYPE"); return false; }
  return it->second.zset.remove(member);
}

bool Database::zscore(const std::string& key, const std::string& member, double& out, Status& status) {
  drop_if_expired(key);
  status = Status::ok();
  auto it = data_.find(key);
  if (it == data_.end()) return false;
  if (it->second.type != ValueType::SortedSet) { status = Status::err(StatusCode::WrongType, "WRONGTYPE"); return false; }
  return it->second.zset.get_score(member, out);
}

std::vector<std::pair<std::string, double>> Database::zrange(const std::string& key, int64_t start, int64_t stop, Status& status) {
  drop_if_expired(key);
  status = Status::ok();
  auto it = data_.find(key);
  if (it == data_.end()) return {};
  if (it->second.type != ValueType::SortedSet) { status = Status::err(StatusCode::WrongType, "WRONGTYPE"); return {}; }
  return it->second.zset.range(start, stop);
}

size_t Database::zcard(const std::string& key, Status& status) {
  drop_if_expired(key);
  status = Status::ok();
  auto it = data_.find(key);
  if (it == data_.end()) return 0;
  if (it->second.type != ValueType::SortedSet) { status = Status::err(StatusCode::WrongType, "WRONGTYPE"); return 0; }
  return it->second.zset.size();
}

}  // namespace memkv
