#ifndef MEMKV_LFU_TRACKER_HPP
#define MEMKV_LFU_TRACKER_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>

namespace memkv {

class LfuTracker {
 public:
  void touch(const std::string& key);
  void remove(const std::string& key);
  bool pop_least_used(std::string& out_key);
  uint64_t count_of(const std::string& key) const;
  size_t size() const { return freq_.size(); }

 private:
  std::unordered_map<std::string, uint64_t> freq_;
};

}  // namespace memkv

#endif
