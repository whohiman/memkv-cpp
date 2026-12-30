#ifndef MEMKV_LIMITS_HPP
#define MEMKV_LIMITS_HPP
#include <cstddef>
namespace memkv {
constexpr size_t kDefaultMaxKeyLen = 4096;
constexpr size_t kDefaultSlowlogSize = 64;
constexpr size_t kDefaultBloomBits = 2048;
}
#endif
