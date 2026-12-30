#include "test_framework.hpp"
#include "memkv/glob.hpp"
inline void run_test_glob() {
  ASSERT_TRUE(memkv::glob_match("user:*", "user:42"));
  ASSERT_TRUE(memkv::glob_match("a?c", "abc"));
  ASSERT_TRUE(!memkv::glob_match("a?c", "ac"));
  ASSERT_TRUE(memkv::glob_match("*foo*bar", "xxfooyybar"));
}
