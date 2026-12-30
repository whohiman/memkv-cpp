#ifndef MEMKV_HASH_UTILS_HPP
#define MEMKV_HASH_UTILS_HPP

#include <cstdint>
#include <string>

namespace memkv {

uint64_t fnv1a_64(const std::string& s);
uint64_t murmur_mix64(uint64_t k);

}  // namespace memkv

#endif
