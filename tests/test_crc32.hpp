#include "test_framework.hpp"
#include "memkv/crc32.hpp"
inline void run_test_crc32() {
  ASSERT_EQ(memkv::crc32_hex("123456789"), std::string("cbf43926"));
  ASSERT_TRUE(memkv::crc32_string("abc") != memkv::crc32_string("abd"));
}
