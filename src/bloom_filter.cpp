#include "memkv/bloom_filter.hpp"

#include "memkv/hash_utils.hpp"

namespace memkv {

BloomFilter::BloomFilter(size_t num_bits, size_t num_hashes)
    : bits_(num_bits == 0 ? 64 : num_bits, false), num_hashes_(num_hashes == 0 ? 1 : num_hashes) {}

void BloomFilter::add(const std::string& item) {
  uint64_t h1 = fnv1a_64(item);
  uint64_t h2 = murmur_mix64(h1 ^ 0x9e3779b97f4a7c15ULL);
  for (size_t i = 0; i < num_hashes_; ++i) {
    bits_[(h1 + i * h2) % bits_.size()] = true;
  }
}

bool BloomFilter::possibly_contains(const std::string& item) const {
  uint64_t h1 = fnv1a_64(item);
  uint64_t h2 = murmur_mix64(h1 ^ 0x9e3779b97f4a7c15ULL);
  for (size_t i = 0; i < num_hashes_; ++i) {
    if (!bits_[(h1 + i * h2) % bits_.size()]) return false;
  }
  return true;
}

void BloomFilter::clear() {
  std::fill(bits_.begin(), bits_.end(), false);
}

}  // namespace memkv
