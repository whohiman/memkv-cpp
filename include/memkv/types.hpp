#ifndef MEMKV_TYPES_HPP
#define MEMKV_TYPES_HPP

#include <cstdint>
#include <deque>
#include <string>
#include <unordered_map>
#include <unordered_set>

namespace memkv {

enum class ValueType {
  String,
  List,
  Hash,
  Set,
  SortedSet
};

enum class EvictionPolicy {
  NoEviction,
  Lru,
  Lfu
};

inline const char* value_type_name(ValueType t) {
  switch (t) {
    case ValueType::String: return "string";
    case ValueType::List: return "list";
    case ValueType::Hash: return "hash";
    case ValueType::Set: return "set";
    case ValueType::SortedSet: return "zset";
  }
  return "none";
}

}  // namespace memkv

#endif
