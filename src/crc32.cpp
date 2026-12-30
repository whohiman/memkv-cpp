#include "memkv/crc32.hpp"

#include <cstdio>

namespace memkv {

namespace {
uint32_t table[256];
bool initialized = false;

void init_table() {
  if (initialized) return;
  for (uint32_t i = 0; i < 256; ++i) {
    uint32_t c = i;
    for (int j = 0; j < 8; ++j) {
      c = (c & 1) ? (0xEDB88320U ^ (c >> 1)) : (c >> 1);
    }
    table[i] = c;
  }
  initialized = true;
}
}  // namespace

uint32_t crc32_compute(const char* data, size_t len) {
  init_table();
  uint32_t crc = 0xFFFFFFFFU;
  for (size_t i = 0; i < len; ++i) {
    crc = table[(crc ^ static_cast<unsigned char>(data[i])) & 0xFFU] ^ (crc >> 8);
  }
  return crc ^ 0xFFFFFFFFU;
}

uint32_t crc32_string(const std::string& s) {
  return crc32_compute(s.data(), s.size());
}

std::string crc32_hex(const std::string& s) {
  char buf[16];
  std::snprintf(buf, sizeof(buf), "%08x", crc32_string(s));
  return std::string(buf);
}

}  // namespace memkv
