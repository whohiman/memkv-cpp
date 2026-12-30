#ifndef MEMKV_BLOOM_FILTER_HPP
#define MEMKV_BLOOM_FILTER_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace memkv {

class BloomFilter {
 public:
  BloomFilter(size_t num_bits = 1024, size_t num_hashes = 3);
  void add(const std::string& item);
  bool possibly_contains(const std::string& item) const;
  void clear();
  size_t bit_count() const { return bits_.size(); }

 private:
  std::vector<bool> bits_;
  size_t num_hashes_;
};

}  // namespace memkv

#endif
