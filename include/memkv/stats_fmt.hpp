#ifndef MEMKV_STATS_FMT_HPP
#define MEMKV_STATS_FMT_HPP
#include <sstream>
#include <string>
#include "memkv/stats.hpp"
namespace memkv {
inline std::string format_stats(const DbStats& s) {
  std::ostringstream oss;
  oss << "cmds=" << s.commands_processed << " hits=" << s.keyspace_hits << " misses=" << s.keyspace_misses << " hit_rate=" << s.hit_rate() << "%";
  return oss.str();
}
}
#endif
