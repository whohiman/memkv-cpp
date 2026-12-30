#ifndef MEMKV_SCAN_CURSOR_HPP
#define MEMKV_SCAN_CURSOR_HPP
#include <cstddef>
#include <string>
#include <vector>
namespace memkv {
struct ScanPage { size_t next_cursor; std::vector<std::string> keys; };
inline ScanPage paginate_keys(const std::vector<std::string>& all, size_t cursor, size_t count) {
  if (cursor >= all.size() || count == 0) return {0, {}};
  size_t end = cursor + count;
  if (end > all.size()) end = all.size();
  size_t nxt = end < all.size() ? end : 0;
  return {nxt, std::vector<std::string>(all.begin() + cursor, all.begin() + end)};
}
}
#endif
