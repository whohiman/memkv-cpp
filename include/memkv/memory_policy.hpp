#ifndef MEMKV_MEMORY_POLICY_HPP
#define MEMKV_MEMORY_POLICY_HPP
#include <cstddef>
namespace memkv {
inline bool exceeds_limit(size_t current, size_t limit) { return limit > 0 && current > limit; }
}
#endif
