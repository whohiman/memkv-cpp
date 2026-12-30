#include "test_framework.hpp"
#include "memkv/hash_utils.hpp"
inline void run_test_hash_utils() {
  ASSERT_EQ(memkv::fnv1a_64("hello"), memkv::fnv1a_64("hello"));
  ASSERT_TRUE(memkv::fnv1a_64("hello") != memkv::fnv1a_64("world"));
  ASSERT_TRUE(memkv::murmur_mix64(1) != memkv::murmur_mix64(2));
}
