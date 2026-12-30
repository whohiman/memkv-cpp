#ifndef MEMKV_KEY_META_HPP
#define MEMKV_KEY_META_HPP
#include <cstdint>
#include "memkv/types.hpp"
namespace memkv {
struct KeyMeta { ValueType type; int64_t expire_at_ms; uint64_t hits; };
}
#endif
