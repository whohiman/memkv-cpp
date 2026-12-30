#ifndef MEMKV_SAFE_MATH_HPP
#define MEMKV_SAFE_MATH_HPP
#include <cstdint>
#include <limits>
namespace memkv {
inline bool safe_add_i64(int64_t a, int64_t b, int64_t& out) {
  if (b > 0 && a > std::numeric_limits<int64_t>::max() - b) return false;
  if (b < 0 && a < std::numeric_limits<int64_t>::min() - b) return false;
  out = a + b; return true;
}
}
#endif
