#ifndef MEMKV_RATE_INFO_HPP
#define MEMKV_RATE_INFO_HPP
#include <cstdint>
namespace memkv {
inline double ops_per_sec(uint64_t ops, double ms) { return ms <= 0.0 ? 0.0 : (ops * 1000.0) / ms; }
}
#endif
