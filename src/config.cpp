#include "memkv/config.hpp"

#include <fstream>

#include "memkv/string_utils.hpp"

namespace memkv {

bool Config::parse_line(const std::string& raw) {
  std::string line = strutil::trim(raw);
  if (line.empty() || line[0] == '#') return true;
  size_t eq = line.find('=');
  if (eq == std::string::npos) return false;
  std::string key = strutil::to_lower(strutil::trim(line.substr(0, eq)));
  std::string val = strutil::trim(line.substr(eq + 1));
  if (key == "max_keys") {
    int64_t n = 0;
    if (!strutil::parse_i64(val, n) || n < 0) return false;
    max_keys = static_cast<size_t>(n);
  } else if (key == "eviction_policy") {
    std::string p = strutil::to_lower(val);
    if (p == "lru") eviction_policy = EvictionPolicy::Lru;
    else if (p == "lfu") eviction_policy = EvictionPolicy::Lfu;
    else if (p == "none" || p == "noeviction") eviction_policy = EvictionPolicy::NoEviction;
    else return false;
  } else if (key == "wal_path") {
    wal_path = val;
  } else if (key == "snapshot_path") {
    snapshot_path = val;
  } else if (key == "append_only") {
    append_only = (strutil::to_lower(val) == "true" || val == "1");
  }
  return true;
}

bool Config::load_file(const std::string& path) {
  std::ifstream in(path.c_str());
  if (!in.is_open()) return false;
  std::string line;
  while (std::getline(in, line)) {
    if (!parse_line(line)) return false;
  }
  return true;
}

}  // namespace memkv
