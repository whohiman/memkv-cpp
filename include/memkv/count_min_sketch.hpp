#ifndef MEMKV_COUNT_MIN_SKETCH_HPP
#define MEMKV_COUNT_MIN_SKETCH_HPP
#include <algorithm>
#include <cstdint>
#include <limits>
#include <string>
#include <vector>
#include "memkv/hash_utils.hpp"
namespace memkv {
class CountMinSketch {
 public:
  CountMinSketch(size_t depth = 4, size_t width = 64) : depth_(depth), width_(width), table_(depth * width, 0) {}
  void add(const std::string& item, uint64_t n = 1) {
    uint64_t h1 = fnv1a_64(item); uint64_t h2 = murmur_mix64(h1);
    for (size_t r = 0; r < depth_; ++r) table_[r * width_ + ((h1 + r * h2) % width_)] += n;
  }
  uint64_t estimate(const std::string& item) const {
    uint64_t h1 = fnv1a_64(item); uint64_t h2 = murmur_mix64(h1);
    uint64_t best = std::numeric_limits<uint64_t>::max();
    for (size_t r = 0; r < depth_; ++r) best = std::min(best, table_[r * width_ + ((h1 + r * h2) % width_)]);
    return best;
  }
 private:
  size_t depth_, width_; std::vector<uint64_t> table_;
};
}
#endif
