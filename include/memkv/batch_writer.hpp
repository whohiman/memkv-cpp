#ifndef MEMKV_BATCH_WRITER_HPP
#define MEMKV_BATCH_WRITER_HPP
#include <string>
#include <utility>
#include <vector>
#include "memkv/database.hpp"
namespace memkv {
inline size_t mset(Database& db, const std::vector<std::pair<std::string, std::string>>& pairs) {
  for (const auto& p : pairs) db.set(p.first, p.second);
  return pairs.size();
}
inline std::vector<std::string> mget(Database& db, const std::vector<std::string>& keys) {
  std::vector<std::string> out;
  for (const auto& k : keys) { std::string v; out.push_back(db.get(k, v) ? v : ""); }
  return out;
}
}
#endif
