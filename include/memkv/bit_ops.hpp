#ifndef MEMKV_BIT_OPS_HPP
#define MEMKV_BIT_OPS_HPP
#include <cstdint>
#include <string>
namespace memkv {
inline bool get_bit(const std::string& s, size_t pos) {
  size_t byte_i = pos / 8;
  if (byte_i >= s.size()) return false;
  return (static_cast<unsigned char>(s[byte_i]) & (1U << (7 - (pos % 8)))) != 0;
}
inline void set_bit(std::string& s, size_t pos, bool val) {
  size_t byte_i = pos / 8;
  if (byte_i >= s.size()) s.resize(byte_i + 1, '\0');
  unsigned char mask = static_cast<unsigned char>(1U << (7 - (pos % 8)));
  if (val) s[byte_i] = static_cast<char>(static_cast<unsigned char>(s[byte_i]) | mask);
  else s[byte_i] = static_cast<char>(static_cast<unsigned char>(s[byte_i]) & ~mask);
}
inline size_t bit_count(const std::string& s) {
  size_t total = 0;
  for (unsigned char c : s) { while (c) { c &= static_cast<unsigned char>(c - 1); ++total; } }
  return total;
}
}
#endif
