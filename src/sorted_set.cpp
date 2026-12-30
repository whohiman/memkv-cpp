#include "memkv/sorted_set.hpp"

#include <algorithm>

namespace memkv {

bool SortedSet::add(const std::string& member, double score) {
  bool inserted = scores_.find(member) == scores_.end();
  scores_[member] = score;
  return inserted;
}

bool SortedSet::remove(const std::string& member) {
  return scores_.erase(member) > 0;
}

bool SortedSet::get_score(const std::string& member, double& out) const {
  auto it = scores_.find(member);
  if (it == scores_.end()) return false;
  out = it->second;
  return true;
}

double SortedSet::incr_by(const std::string& member, double delta) {
  double cur = 0.0;
  auto it = scores_.find(member);
  if (it != scores_.end()) cur = it->second;
  double updated = cur + delta;
  scores_[member] = updated;
  return updated;
}

std::vector<std::pair<std::string, double>> SortedSet::items() const {
  std::vector<std::pair<std::string, double>> out(scores_.begin(), scores_.end());
  std::sort(out.begin(), out.end(), [](const std::pair<std::string, double>& a,
                                       const std::pair<std::string, double>& b) {
    if (a.second != b.second) return a.second < b.second;
    return a.first < b.first;
  });
  return out;
}

int64_t SortedSet::rank(const std::string& member) const {
  auto all = items();
  for (size_t i = 0; i < all.size(); ++i) {
    if (all[i].first == member) return static_cast<int64_t>(i);
  }
  return -1;
}

std::vector<std::pair<std::string, double>> SortedSet::range(int64_t start, int64_t stop) const {
  auto all = items();
  int64_t n = static_cast<int64_t>(all.size());
  if (n == 0) return {};
  if (start < 0) start = n + start;
  if (stop < 0) stop = n + stop;
  if (start < 0) start = 0;
  if (stop >= n) stop = n - 1;
  if (start > stop) return {};
  return std::vector<std::pair<std::string, double>>(all.begin() + start, all.begin() + stop + 1);
}

}  // namespace memkv
