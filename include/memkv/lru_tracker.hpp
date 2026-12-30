#ifndef MEMKV_LRU_TRACKER_HPP
#define MEMKV_LRU_TRACKER_HPP

#include <cstddef>
#include <list>
#include <string>
#include <unordered_map>

namespace memkv {

class LruTracker {
 public:
  void touch(const std::string& key);
  void remove(const std::string& key);
  bool pop_oldest(std::string& out_key);
  size_t size() const { return index_.size(); }

 private:
  std::list<std::string> order_;
  std::unordered_map<std::string, std::list<std::string>::iterator> index_;
};

}  // namespace memkv

#endif
