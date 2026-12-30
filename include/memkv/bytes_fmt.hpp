#ifndef MEMKV_BYTES_FMT_HPP
#define MEMKV_BYTES_FMT_HPP
#include <cstdio>
#include <string>
namespace memkv {
inline std::string format_bytes(size_t b) {
  char buf[32];
  if (b < 1024) std::snprintf(buf, sizeof(buf), "%zu B", b);
  else if (b < 1024 * 1024) std::snprintf(buf, sizeof(buf), "%.1f KiB", b / 1024.0);
  else std::snprintf(buf, sizeof(buf), "%.1f MiB", b / (1024.0 * 1024.0));
  return std::string(buf);
}
}
#endif
