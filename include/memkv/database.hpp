#ifndef MEMKV_DATABASE_HPP
#define MEMKV_DATABASE_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "memkv/clock.hpp"
#include "memkv/lfu_tracker.hpp"
#include "memkv/lru_tracker.hpp"
#include "memkv/stats.hpp"
#include "memkv/status.hpp"
#include "memkv/ttl_index.hpp"
#include "memkv/types.hpp"
#include "memkv/value.hpp"

namespace memkv {

class Database {
 public:
  explicit Database(const Clock* clock = nullptr, size_t max_keys = 0, EvictionPolicy policy = EvictionPolicy::Lru);

  void set_max_keys(size_t max_keys) { max_keys_ = max_keys; }
  void set_eviction_policy(EvictionPolicy policy) { policy_ = policy; }

  // String & general operations
  void set(const std::string& key, const std::string& value, int64_t ttl_ms = 0);
  bool setnx(const std::string& key, const std::string& value);
  bool get(const std::string& key, std::string& out);
  bool del(const std::string& key);
  bool exists(const std::string& key);
  bool expire(const std::string& key, int64_t ttl_ms);
  int64_t ttl_seconds(const std::string& key);
  bool persist(const std::string& key);
  std::string type_of(const std::string& key);
  bool rename(const std::string& old_key, const std::string& new_key, Status& status);
  bool incr_by(const std::string& key, int64_t delta, int64_t& out, Status& status);
  size_t append_str(const std::string& key, const std::string& suffix, Status& status);
  std::vector<std::string> keys(const std::string& pattern = "*");
  size_t purge_expired();
  void flush();
  size_t db_size();
  size_t approx_memory_bytes() const;

  // List operations
  size_t lpush(const std::string& key, const std::string& val, Status& status);
  size_t rpush(const std::string& key, const std::string& val, Status& status);
  bool lpop(const std::string& key, std::string& out, Status& status);
  bool rpop(const std::string& key, std::string& out, Status& status);
  std::vector<std::string> lrange(const std::string& key, int64_t start, int64_t stop, Status& status);
  size_t llen(const std::string& key, Status& status);

  // Hash operations
  bool hset(const std::string& key, const std::string& field, const std::string& val, Status& status);
  bool hget(const std::string& key, const std::string& field, std::string& out, Status& status);
  bool hdel(const std::string& key, const std::string& field, Status& status);
  std::vector<std::pair<std::string, std::string>> hgetall(const std::string& key, Status& status);
  size_t hlen(const std::string& key, Status& status);

  // Set operations
  bool sadd(const std::string& key, const std::string& member, Status& status);
  bool srem(const std::string& key, const std::string& member, Status& status);
  bool sismember(const std::string& key, const std::string& member, Status& status);
  std::vector<std::string> smembers(const std::string& key, Status& status);
  size_t scard(const std::string& key, Status& status);

  // Sorted set operations
  bool zadd(const std::string& key, double score, const std::string& member, Status& status);
  bool zrem(const std::string& key, const std::string& member, Status& status);
  bool zscore(const std::string& key, const std::string& member, double& out, Status& status);
  std::vector<std::pair<std::string, double>> zrange(const std::string& key, int64_t start, int64_t stop, Status& status);
  size_t zcard(const std::string& key, Status& status);

  // Snapshot helpers
  const std::unordered_map<std::string, Value>& raw_data() const { return data_; }
  const TtlIndex& raw_ttl() const { return ttl_; }
  const Clock& clock() const { return *clock_; }
  DbStats& stats() { return stats_; }
  const DbStats& stats() const { return stats_; }

 private:
  void ensure_capacity_for_insert(const std::string& key);
  bool drop_if_expired(const std::string& key);
  void record_access(const std::string& key);
  void erase_internal(const std::string& key);

  SystemClock default_clock_;
  const Clock* clock_;
  size_t max_keys_;
  EvictionPolicy policy_;
  std::unordered_map<std::string, Value> data_;
  TtlIndex ttl_;
  LruTracker lru_;
  LfuTracker lfu_;
  DbStats stats_;
};

}  // namespace memkv

#endif
