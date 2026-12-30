#include "memkv/lru_tracker.hpp"

namespace memkv {

void LruTracker::touch(const std::string& key) {
  auto it = index_.find(key);
  if (it != index_.end()) {
    order_.erase(it->second);
  }
  order_.push_front(key);
  index_[key] = order_.begin();
}

void LruTracker::remove(const std::string& key) {
  auto it = index_.find(key);
  if (it != index_.end()) {
    order_.erase(it->second);
    index_.erase(it);
  }
}

bool LruTracker::pop_oldest(std::string& out_key) {
  if (order_.empty()) return false;
  out_key = order_.back();
  index_.erase(out_key);
  order_.pop_back();
  return true;
}

}  // namespace memkv
