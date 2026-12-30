#ifndef MEMKV_CHECKSUM_LINE_HPP
#define MEMKV_CHECKSUM_LINE_HPP
#include <string>
#include "memkv/crc32.hpp"
namespace memkv {
inline std::string seal_line(const std::string& payload) { return crc32_hex(payload) + "|" + payload; }
inline bool verify_line(const std::string& sealed, std::string& out_payload) {
  size_t bar = sealed.find('|');
  if (bar == std::string::npos) return false;
  std::string body = sealed.substr(bar + 1);
  if (crc32_hex(body) != sealed.substr(0, bar)) return false;
  out_payload = body;
  return true;
}
}
#endif
