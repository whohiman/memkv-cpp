#ifndef MEMKV_VARINT_HPP
#define MEMKV_VARINT_HPP
#include <cstdint>
#include <string>
namespace memkv {
inline void encode_varint(uint64_t v, std::string& out) {
  while (v >= 0x80) { out.push_back(static_cast<char>((v & 0x7F) | 0x80)); v >>= 7; }
  out.push_back(static_cast<char>(v));
}
inline bool decode_varint(const std::string& in, size_t& pos, uint64_t& out) {
  out = 0; int shift = 0;
  while (pos < in.size() && shift < 64) {
    unsigned char b = static_cast<unsigned char>(in[pos++]);
    out |= static_cast<uint64_t>(b & 0x7F) << shift;
    if ((b & 0x80) == 0) return true;
    shift += 7;
  }
  return false;
}
}
#endif
