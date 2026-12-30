#ifndef MEMKV_HEX_HPP
#define MEMKV_HEX_HPP
#include <string>
namespace memkv {
inline std::string to_hex(const std::string& raw) {
  static const char* d = "0123456789abcdef";
  std::string out; out.reserve(raw.size() * 2);
  for (unsigned char c : raw) { out.push_back(d[c >> 4]); out.push_back(d[c & 0xF]); }
  return out;
}
}
#endif
