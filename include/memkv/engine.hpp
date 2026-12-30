#ifndef MEMKV_ENGINE_HPP
#define MEMKV_ENGINE_HPP

#include <string>
#include <vector>

#include "memkv/bloom_filter.hpp"
#include "memkv/config.hpp"
#include "memkv/database.hpp"
#include "memkv/hyperloglog.hpp"
#include "memkv/pubsub.hpp"
#include "memkv/ring_buffer.hpp"
#include "memkv/wal.hpp"

namespace memkv {

class Engine {
 public:
  explicit Engine(const Config& cfg = Config(), const Clock* clock = nullptr);

  std::string execute_line(const std::string& line);
  std::string execute(const std::vector<std::string>& args);
  Status recover_wal(uint64_t& replayed, uint64_t& corrupt);

  Database& db() { return db_; }
  PubSubHub& pubsub() { return pubsub_; }
  WriteAheadLog& wal() { return wal_; }
  const RingBuffer<std::string>& slowlog() const { return slowlog_; }

 private:
  std::string dispatch(const std::vector<std::string>& args, bool record_wal);
  static bool is_write_command(const std::string& cmd);

  Config config_;
  Database db_;
  WriteAheadLog wal_;
  PubSubHub pubsub_;
  BloomFilter bloom_;
  HyperLogLog hll_;
  RingBuffer<std::string> slowlog_;
  bool in_tx_;
  std::vector<std::vector<std::string>> tx_queue_;
};

}  // namespace memkv

#endif
