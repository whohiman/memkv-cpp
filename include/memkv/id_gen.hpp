#ifndef MEMKV_ID_GEN_HPP
#define MEMKV_ID_GEN_HPP
#include <cstdint>
#include <string>
namespace memkv {
class SequenceIdGen {
 public:
  explicit SequenceIdGen(uint64_t start = 1) : next_(start) {}
  uint64_t next() { return next_++; }
  std::string next_str(const std::string& prefix) { return prefix + std::to_string(next_++); }
 private:
  uint64_t next_;
};
}
#endif
