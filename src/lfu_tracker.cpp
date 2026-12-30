#include "memkv/lfu_tracker.hpp"

namespace memkv {

void LfuTracker::touch(const std::string& key) {
  freq_[key] += 1;
}

void LfuTracker::remove(const std::string& key) {
  freq_.erase(key);
}

uint64_t LfuTracker::count_of(const std::string& key) const {
  auto it = freq_.find(key);
  return it == freq_.end() ? 0 : it->second;
}

bool LfuTracker::pop_least_used(std::string& out_key) {
  if (freq_.empty()) return false;
  auto best = freq_.begin();
  for (auto it = freq_.begin(); it != freq_.end(); ++it) {
    if (it->second < best->second) best = it;
  }
  out_key = best->first;
  freq_.erase(best);
  return true;
}

}  // namespace memkv
