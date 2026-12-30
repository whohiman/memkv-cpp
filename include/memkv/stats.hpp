#ifndef MEMKV_STATS_HPP
#define MEMKV_STATS_HPP

#include <cstdint>
#include <string>

namespace memkv {

struct DbStats {
  uint64_t commands_processed = 0;
  uint64_t keyspace_hits = 0;
  uint64_t keyspace_misses = 0;
  uint64_t evicted_keys = 0;
  uint64_t expired_keys = 0;
  uint64_t wal_records_written = 0;

  double hit_rate() const {
    uint64_t total = keyspace_hits + keyspace_misses;
    return total == 0 ? 0.0 : (static_cast<double>(keyspace_hits) * 100.0) / total;
  }
};

}  // namespace memkv

#endif
