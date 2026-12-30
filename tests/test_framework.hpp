#ifndef MEMKV_TEST_FRAMEWORK_HPP
#define MEMKV_TEST_FRAMEWORK_HPP

#include <cstdlib>
#include <iostream>
#include <string>

namespace memkv_test {

inline int& failures() {
  static int f = 0;
  return f;
}

inline int& checks() {
  static int c = 0;
  return c;
}

inline void check(bool cond, const std::string& expr, const char* file, int line) {
  ++checks();
  if (!cond) {
    ++failures();
    std::cerr << "[FAIL] " << file << ":" << line << " -> " << expr << "\n";
  }
}

template <typename A, typename B>
inline void check_eq(const A& a, const B& b, const char* expr, const char* file, int line) {
  ++checks();
  if (!(a == b)) {
    ++failures();
    std::cerr << "[FAIL] " << file << ":" << line << " -> " << expr << " (got " << a << ", expected " << b << ")\n";
  }
}

}  // namespace memkv_test

#define ASSERT_TRUE(cond) memkv_test::check((cond), #cond, __FILE__, __LINE__)
#define ASSERT_EQ(a, b) memkv_test::check_eq((a), (b), #a " == " #b, __FILE__, __LINE__)

#endif
