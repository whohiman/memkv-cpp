#ifndef MEMKV_BACKOFF_HPP
#define MEMKV_BACKOFF_HPP
#include <algorithm>
#include <cstdint>
namespace memkv {
inline int64_t exp_backoff_ms(int attempt, int64_t base_ms = 50, int64_t max_ms = 5000) {
  int64_t delay = base_ms;
  for (int i = 0; i < attempt && delay < max_ms; ++i) delay = std::min(max_ms, delay * 2);
  return delay;
}
}
#endif
