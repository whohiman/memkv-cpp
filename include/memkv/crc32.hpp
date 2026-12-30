#ifndef MEMKV_CRC32_HPP
#define MEMKV_CRC32_HPP

#include <cstddef>
#include <cstdint>
#include <string>

namespace memkv {

uint32_t crc32_compute(const char* data, size_t len);
uint32_t crc32_string(const std::string& s);
std::string crc32_hex(const std::string& s);

}  // namespace memkv

#endif
