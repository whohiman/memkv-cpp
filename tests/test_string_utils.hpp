#include "test_framework.hpp"
#include "memkv/string_utils.hpp"
inline void run_test_string_utils() {
  using namespace memkv::strutil;
  ASSERT_EQ(trim("  hi  "), std::string("hi"));
  ASSERT_EQ(to_upper("abc"), std::string("ABC"));
  ASSERT_EQ(to_lower("XYZ"), std::string("xyz"));
  ASSERT_TRUE(starts_with("memkv", "mem"));
  ASSERT_TRUE(ends_with("memkv", "kv"));
  auto parts = split("a,b,c", ',');
  ASSERT_EQ(parts.size(), static_cast<size_t>(3));
  ASSERT_EQ(join(parts, "-"), std::string("a-b-c"));
  int64_t n = 0; ASSERT_TRUE(parse_i64("-42", n)); ASSERT_EQ(n, static_cast<int64_t>(-42));
  ASSERT_EQ(unescape_line(escape_line("a\tb\nc")), std::string("a\tb\nc"));
}
