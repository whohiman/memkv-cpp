#ifndef MEMKV_DURATION_HPP
#define MEMKV_DURATION_HPP
#include <cstdint>
namespace memkv {
constexpr int64_t seconds_to_ms(int64_t s) { return s * 1000; }
constexpr int64_t minutes_to_ms(int64_t m) { return m * 60000; }
constexpr int64_t hours_to_ms(int64_t h) { return h * 3600000; }
}
#endif
