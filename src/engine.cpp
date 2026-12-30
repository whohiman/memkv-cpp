#include "memkv/engine.hpp"

#include <sstream>

#include "memkv/command_parser.hpp"
#include "memkv/snapshot.hpp"
#include "memkv/string_utils.hpp"
#include "memkv/version.hpp"

namespace memkv {

Engine::Engine(const Config& cfg, const Clock* clock)
    : config_(cfg),
      db_(clock, cfg.max_keys, cfg.eviction_policy),
      wal_(cfg.wal_path),
      bloom_(2048, 3),
      hll_(10),
      slowlog_(64),
      in_tx_(false) {}

bool Engine::is_write_command(const std::string& cmd) {
  return cmd == "SET" || cmd == "SETNX" || cmd == "DEL" || cmd == "EXPIRE" || cmd == "PERSIST" ||
         cmd == "RENAME" || cmd == "INCR" || cmd == "INCRBY" || cmd == "DECR" || cmd == "APPEND" ||
         cmd == "LPUSH" || cmd == "RPUSH" || cmd == "LPOP" || cmd == "RPOP" ||
         cmd == "HSET" || cmd == "HDEL" || cmd == "SADD" || cmd == "SREM" ||
         cmd == "ZADD" || cmd == "ZREM" || cmd == "FLUSHDB";
}

Status Engine::recover_wal(uint64_t& replayed, uint64_t& corrupt) {
  replayed = 0;
  std::vector<std::vector<std::string>> cmds;
  Status st = wal_.replay(cmds, corrupt);
  if (!st.is_ok()) return st;
  for (const auto& cmd : cmds) {
    dispatch(cmd, false);
    ++replayed;
  }
  return Status::ok();
}

std::string Engine::execute_line(const std::string& line) {
  auto args = tokenize_command(line);
  if (args.empty()) return "";
  return execute(args);
}

std::string Engine::execute(const std::vector<std::string>& args) {
  if (args.empty()) return "";
  std::string cmd = strutil::to_upper(args[0]);
  if (in_tx_ && cmd != "EXEC" && cmd != "DISCARD") {
    tx_queue_.push_back(args);
    return "QUEUED";
  }
  if (cmd == "MULTI") {
    in_tx_ = true;
    tx_queue_.clear();
    return "OK";
  }
  if (cmd == "DISCARD") {
    in_tx_ = false;
    tx_queue_.clear();
    return "OK";
  }
  if (cmd == "EXEC") {
    if (!in_tx_) return "(error) EXEC without MULTI";
    in_tx_ = false;
    std::vector<std::string> results;
    for (const auto& q : tx_queue_) results.push_back(dispatch(q, true));
    tx_queue_.clear();
    return strutil::join(results, "\n");
  }
  return dispatch(args, true);
}

std::string Engine::dispatch(const std::vector<std::string>& args, bool record_wal) {
  std::string cmd = strutil::to_upper(args[0]);
  db_.stats().commands_processed += 1;
  slowlog_.push(strutil::join(args, " "));
  Status st = Status::ok();

  if (record_wal && wal_.enabled() && is_write_command(cmd)) {
    wal_.append(args);
    db_.stats().wal_records_written += 1;
  }

  if (cmd == "PING") return args.size() > 1 ? args[1] : "PONG";
  if (cmd == "VERSION") return kVersion;
  if (cmd == "DBSIZE") return std::to_string(db_.db_size());
  if (cmd == "FLUSHDB") { db_.flush(); return "OK"; }

  if (cmd == "SET" && args.size() >= 3) {
    int64_t ttl_ms = 0;
    if (args.size() >= 5 && strutil::to_upper(args[3]) == "EX") {
      int64_t sec = 0;
      if (!strutil::parse_i64(args[4], sec) || sec < 0) return "(error) invalid EX";
      ttl_ms = sec * 1000;
    } else if (args.size() >= 5 && strutil::to_upper(args[3]) == "PX") {
      if (!strutil::parse_i64(args[4], ttl_ms) || ttl_ms < 0) return "(error) invalid PX";
    }
    db_.set(args[1], args[2], ttl_ms);
    return "OK";
  }
  if (cmd == "SETNX" && args.size() >= 3) return db_.setnx(args[1], args[2]) ? "1" : "0";
  if (cmd == "GET" && args.size() >= 2) {
    std::string val;
    return db_.get(args[1], val) ? val : "(nil)";
  }
  if (cmd == "DEL" && args.size() >= 2) {
    size_t n = 0;
    for (size_t i = 1; i < args.size(); ++i) if (db_.del(args[i])) ++n;
    return std::to_string(n);
  }
  if (cmd == "EXISTS" && args.size() >= 2) return db_.exists(args[1]) ? "1" : "0";
  if (cmd == "EXPIRE" && args.size() >= 3) {
    int64_t sec = 0;
    if (!strutil::parse_i64(args[2], sec)) return "(error) invalid integer";
    return db_.expire(args[1], sec * 1000) ? "1" : "0";
  }
  if (cmd == "TTL" && args.size() >= 2) return std::to_string(db_.ttl_seconds(args[1]));
  if (cmd == "PERSIST" && args.size() >= 2) return db_.persist(args[1]) ? "1" : "0";
  if (cmd == "TYPE" && args.size() >= 2) return db_.type_of(args[1]);
  if (cmd == "RENAME" && args.size() >= 3) {
    return db_.rename(args[1], args[2], st) ? "OK" : "(error) " + st.message;
  }
  if (cmd == "INCR" && args.size() >= 2) {
    int64_t out = 0;
    return db_.incr_by(args[1], 1, out, st) ? std::to_string(out) : "(error) " + st.message;
  }
  if (cmd == "DECR" && args.size() >= 2) {
    int64_t out = 0;
    return db_.incr_by(args[1], -1, out, st) ? std::to_string(out) : "(error) " + st.message;
  }
  if (cmd == "INCRBY" && args.size() >= 3) {
    int64_t delta = 0, out = 0;
    if (!strutil::parse_i64(args[2], delta)) return "(error) invalid integer";
    return db_.incr_by(args[1], delta, out, st) ? std::to_string(out) : "(error) " + st.message;
  }
  if (cmd == "APPEND" && args.size() >= 3) {
    size_t len = db_.append_str(args[1], args[2], st);
    return st.is_ok() ? std::to_string(len) : "(error) " + st.message;
  }
  if (cmd == "KEYS") {
    auto ks = db_.keys(args.size() >= 2 ? args[1] : "*");
    return ks.empty() ? "(empty)" : strutil::join(ks, "\n");
  }
  if (cmd == "LPUSH" && args.size() >= 3) {
    size_t n = db_.lpush(args[1], args[2], st);
    return st.is_ok() ? std::to_string(n) : "(error) " + st.message;
  }
  if (cmd == "RPUSH" && args.size() >= 3) {
    size_t n = db_.rpush(args[1], args[2], st);
    return st.is_ok() ? std::to_string(n) : "(error) " + st.message;
  }
  if (cmd == "LPOP" && args.size() >= 2) {
    std::string out;
    bool ok = db_.lpop(args[1], out, st);
    if (!st.is_ok()) return "(error) " + st.message;
    return ok ? out : "(nil)";
  }
  if (cmd == "RPOP" && args.size() >= 2) {
    std::string out;
    bool ok = db_.rpop(args[1], out, st);
    if (!st.is_ok()) return "(error) " + st.message;
    return ok ? out : "(nil)";
  }
  if (cmd == "LRANGE" && args.size() >= 4) {
    int64_t a = 0, b = 0;
    if (!strutil::parse_i64(args[2], a) || !strutil::parse_i64(args[3], b)) return "(error) invalid integer";
    auto items = db_.lrange(args[1], a, b, st);
    if (!st.is_ok()) return "(error) " + st.message;
    return items.empty() ? "(empty)" : strutil::join(items, "\n");
  }
  if (cmd == "LLEN" && args.size() >= 2) {
    size_t n = db_.llen(args[1], st);
    return st.is_ok() ? std::to_string(n) : "(error) " + st.message;
  }
  if (cmd == "HSET" && args.size() >= 4) {
    bool added = db_.hset(args[1], args[2], args[3], st);
    if (!st.is_ok()) return "(error) " + st.message;
    return added ? "1" : "0";
  }
  if (cmd == "HGET" && args.size() >= 3) {
    std::string out;
    bool ok = db_.hget(args[1], args[2], out, st);
    if (!st.is_ok()) return "(error) " + st.message;
    return ok ? out : "(nil)";
  }
  if (cmd == "HDEL" && args.size() >= 3) {
    bool ok = db_.hdel(args[1], args[2], st);
    if (!st.is_ok()) return "(error) " + st.message;
    return ok ? "1" : "0";
  }
  if (cmd == "HLEN" && args.size() >= 2) {
    size_t n = db_.hlen(args[1], st);
    return st.is_ok() ? std::to_string(n) : "(error) " + st.message;
  }
  if (cmd == "SADD" && args.size() >= 3) {
    bool added = db_.sadd(args[1], args[2], st);
    if (!st.is_ok()) return "(error) " + st.message;
    return added ? "1" : "0";
  }
  if (cmd == "SREM" && args.size() >= 3) {
    bool ok = db_.srem(args[1], args[2], st);
    if (!st.is_ok()) return "(error) " + st.message;
    return ok ? "1" : "0";
  }
  if (cmd == "SISMEMBER" && args.size() >= 3) {
    bool ok = db_.sismember(args[1], args[2], st);
    if (!st.is_ok()) return "(error) " + st.message;
    return ok ? "1" : "0";
  }
  if (cmd == "SMEMBERS" && args.size() >= 2) {
    auto items = db_.smembers(args[1], st);
    if (!st.is_ok()) return "(error) " + st.message;
    return items.empty() ? "(empty)" : strutil::join(items, "\n");
  }
  if (cmd == "SCARD" && args.size() >= 2) {
    size_t n = db_.scard(args[1], st);
    return st.is_ok() ? std::to_string(n) : "(error) " + st.message;
  }
  if (cmd == "ZADD" && args.size() >= 4) {
    double score = 0.0;
    if (!strutil::parse_double(args[2], score)) return "(error) invalid score";
    bool added = db_.zadd(args[1], score, args[3], st);
    if (!st.is_ok()) return "(error) " + st.message;
    return added ? "1" : "0";
  }
  if (cmd == "ZCARD" && args.size() >= 2) {
    size_t n = db_.zcard(args[1], st);
    return st.is_ok() ? std::to_string(n) : "(error) " + st.message;
  }
  if (cmd == "ZRANGE" && args.size() >= 4) {
    int64_t a = 0, b = 0;
    if (!strutil::parse_i64(args[2], a) || !strutil::parse_i64(args[3], b)) return "(error) invalid integer";
    auto items = db_.zrange(args[1], a, b, st);
    if (!st.is_ok()) return "(error) " + st.message;
    std::vector<std::string> names;
    for (const auto& p : items) names.push_back(p.first);
    return names.empty() ? "(empty)" : strutil::join(names, "\n");
  }
  if (cmd == "PUBLISH" && args.size() >= 3) {
    return std::to_string(pubsub_.publish(args[1], args[2]));
  }
  if (cmd == "BF.ADD" && args.size() >= 2) { bloom_.add(args[1]); return "1"; }
  if (cmd == "BF.EXISTS" && args.size() >= 2) { return bloom_.possibly_contains(args[1]) ? "1" : "0"; }
  if (cmd == "PFADD" && args.size() >= 2) { hll_.add(args[1]); return "1"; }
  if (cmd == "PFCOUNT") { return std::to_string(hll_.count()); }
  if (cmd == "SAVE" && args.size() >= 2) {
    st = save_snapshot(db_, args[1]);
    return st.is_ok() ? "OK" : "(error) " + st.message;
  }
  if (cmd == "LOAD" && args.size() >= 2) {
    st = load_snapshot(db_, args[1]);
    return st.is_ok() ? "OK" : "(error) " + st.message;
  }
  if (cmd == "INFO") {
    std::ostringstream oss;
    oss << "version:" << kVersion << "\n"
        << "keys:" << db_.db_size() << "\n"
        << "commands:" << db_.stats().commands_processed << "\n"
        << "hits:" << db_.stats().keyspace_hits << "\n"
        << "misses:" << db_.stats().keyspace_misses << "\n"
        << "evicted:" << db_.stats().evicted_keys << "\n"
        << "expired:" << db_.stats().expired_keys << "\n"
        << "memory_bytes:" << db_.approx_memory_bytes();
    return oss.str();
  }
  return "(error) unknown command '" + args[0] + "'";
}

}  // namespace memkv
