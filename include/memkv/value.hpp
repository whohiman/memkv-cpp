#ifndef MEMKV_VALUE_HPP
#define MEMKV_VALUE_HPP

#include <cstddef>
#include <deque>
#include <string>
#include <unordered_map>
#include <unordered_set>

#include "memkv/sorted_set.hpp"
#include "memkv/types.hpp"

namespace memkv {

struct Value {
  ValueType type;
  std::string str;
  std::deque<std::string> list;
  std::unordered_map<std::string, std::string> hash;
  std::unordered_set<std::string> set;
  SortedSet zset;

  Value() : type(ValueType::String) {}
  explicit Value(ValueType t) : type(t) {}

  static Value make_string(const std::string& s) {
    Value v(ValueType::String);
    v.str = s;
    return v;
  }
  static Value make_list() { return Value(ValueType::List); }
  static Value make_hash() { return Value(ValueType::Hash); }
  static Value make_set() { return Value(ValueType::Set); }
  static Value make_zset() { return Value(ValueType::SortedSet); }

  size_t approx_bytes() const {
    size_t total = str.size();
    for (const auto& s : list) total += s.size();
    for (const auto& kv : hash) total += kv.first.size() + kv.second.size();
    for (const auto& s : set) total += s.size();
    total += zset.size() * 32;
    return total + 16;
  }
};

}  // namespace memkv

#endif
