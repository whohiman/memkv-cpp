#ifndef MEMKV_HYPERLOGLOG_HPP
#define MEMKV_HYPERLOGLOG_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace memkv {

class HyperLogLog {
 public:
  explicit HyperLogLog(uint8_t precision = 10);
  void add(const std::string& item);
  uint64_t count() const;
  void merge(const HyperLogLog& other);
  void clear();

 private:
  uint8_t precision_;
  size_t num_registers_;
  std::vector<uint8_t> registers_;
};

}  // namespace memkv

#endif
