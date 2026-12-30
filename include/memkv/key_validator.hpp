#ifndef MEMKV_KEY_VALIDATOR_HPP
#define MEMKV_KEY_VALIDATOR_HPP
#include <string>
#include "memkv/limits.hpp"
namespace memkv {
inline bool is_valid_key(const std::string& key, size_t max_len = kDefaultMaxKeyLen) {
  return !key.empty() && key.size() <= max_len;
}
}
#endif
