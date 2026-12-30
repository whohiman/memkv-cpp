#ifndef MEMKV_COUNTER_MAP_HPP
#define MEMKV_COUNTER_MAP_HPP
#include <cstdint>
#include <string>
#include <unordered_map>
namespace memkv {
class CounterMap {
 public:
  uint64_t inc(const std::string& k, uint64_t d = 1) { return map_[k] += d; }
  uint64_t get(const std::string& k) const { auto it = map_.find(k); return it == map_.end() ? 0 : it->second; }
 private:
  std::unordered_map<std::string, uint64_t> map_;
};
}
#endif
