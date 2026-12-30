#ifndef MEMKV_SLAB_STATS_HPP
#define MEMKV_SLAB_STATS_HPP
#include <cstddef>
namespace memkv {
struct SlabStats { size_t allocations = 0; size_t frees = 0; size_t live() const { return allocations - frees; } };
}
#endif
