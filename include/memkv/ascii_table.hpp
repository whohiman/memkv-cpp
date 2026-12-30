#ifndef MEMKV_ASCII_TABLE_HPP
#define MEMKV_ASCII_TABLE_HPP
#include <string>
#include <utility>
#include <vector>
namespace memkv {
inline std::string format_kv_lines(const std::vector<std::pair<std::string, std::string>>& rows) {
  std::string out;
  for (const auto& p : rows) out += p.first + " = " + p.second + "\n";
  return out;
}
}
#endif
