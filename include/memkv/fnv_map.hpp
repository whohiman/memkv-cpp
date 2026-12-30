#ifndef MEMKV_FNV_MAP_HPP
#define MEMKV_FNV_MAP_HPP
#include <string>
#include <unordered_map>
#include "memkv/hash_utils.hpp"
namespace memkv {
struct FnvHasher { size_t operator()(const std::string& s) const { return static_cast<size_t>(fnv1a_64(s)); } };
template <typename V> using FnvMap = std::unordered_map<std::string, V, FnvHasher>;
}
#endif
