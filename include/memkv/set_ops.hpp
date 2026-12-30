#ifndef MEMKV_SET_OPS_HPP
#define MEMKV_SET_OPS_HPP
#include <algorithm>
#include <string>
#include <vector>
namespace memkv {
inline std::vector<std::string> sorted_union(std::vector<std::string> a, const std::vector<std::string>& b) {
  a.insert(a.end(), b.begin(), b.end());
  std::sort(a.begin(), a.end());
  a.erase(std::unique(a.begin(), a.end()), a.end());
  return a;
}
inline std::vector<std::string> sorted_intersect(const std::vector<std::string>& a, const std::vector<std::string>& b) {
  std::vector<std::string> out;
  for (const auto& x : a) if (std::binary_search(b.begin(), b.end(), x)) out.push_back(x);
  return out;
}
}
#endif
