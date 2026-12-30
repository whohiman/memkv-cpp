#include "memkv/glob.hpp"

namespace memkv {

bool glob_match(const std::string& pattern, const std::string& text) {
  size_t pi = 0, ti = 0, star = std::string::npos, match_pos = 0;
  while (ti < text.size()) {
    if (pi < pattern.size() && (pattern[pi] == '?' || pattern[pi] == text[ti])) {
      ++pi;
      ++ti;
    } else if (pi < pattern.size() && pattern[pi] == '*') {
      star = pi++;
      match_pos = ti;
    } else if (star != std::string::npos) {
      pi = star + 1;
      ti = ++match_pos;
    } else {
      return false;
    }
  }
  while (pi < pattern.size() && pattern[pi] == '*') ++pi;
  return pi == pattern.size();
}

}  // namespace memkv
