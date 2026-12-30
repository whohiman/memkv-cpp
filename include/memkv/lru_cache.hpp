#ifndef MEMKV_LRU_CACHE_HPP
#define MEMKV_LRU_CACHE_HPP
#include <unordered_map>
#include "memkv/lru_tracker.hpp"
namespace memkv {
template <typename V>
class SimpleLruCache {
 public:
  explicit SimpleLruCache(size_t cap) : cap_(cap == 0 ? 1 : cap) {}
  void put(const std::string& k, const V& v) {
    if (data_.find(k) == data_.end() && data_.size() >= cap_) {
      std::string old;
      if (tracker_.pop_oldest(old)) data_.erase(old);
    }
    data_[k] = v; tracker_.touch(k);
  }
  bool get(const std::string& k, V& out) {
    auto it = data_.find(k); if (it == data_.end()) return false;
    tracker_.touch(k); out = it->second; return true;
  }
 private:
  size_t cap_; LruTracker tracker_; std::unordered_map<std::string, V> data_;
};
}
#endif
