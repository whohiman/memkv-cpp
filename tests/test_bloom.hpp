#include "test_framework.hpp"
#include "memkv/bloom_filter.hpp"
inline void run_test_bloom() {
  memkv::BloomFilter bf(1024, 3);
  bf.add("alpha");
  bf.add("beta");
  ASSERT_TRUE(bf.possibly_contains("alpha"));
  ASSERT_TRUE(bf.possibly_contains("beta"));
  bf.clear();
  ASSERT_TRUE(!bf.possibly_contains("alpha"));
}
