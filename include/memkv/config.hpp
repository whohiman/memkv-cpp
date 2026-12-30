#ifndef MEMKV_CONFIG_HPP
#define MEMKV_CONFIG_HPP

#include <cstddef>
#include <string>

#include "memkv/types.hpp"

namespace memkv {

struct Config {
  size_t max_keys = 0;  // 0 = unlimited
  EvictionPolicy eviction_policy = EvictionPolicy::Lru;
  std::string wal_path;
  std::string snapshot_path;
  bool append_only = false;

  bool load_file(const std::string& path);
  bool parse_line(const std::string& line);
};

}  // namespace memkv

#endif
