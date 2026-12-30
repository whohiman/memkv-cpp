#ifndef MEMKV_CONSISTENT_HASH_HPP
#define MEMKV_CONSISTENT_HASH_HPP
#include <cstdint>
#include <map>
#include <string>
#include "memkv/hash_utils.hpp"
namespace memkv {
class ConsistentHashRing {
 public:
  explicit ConsistentHashRing(int replicas = 16) : replicas_(replicas) {}
  void add_node(const std::string& node) {
    for (int i = 0; i < replicas_; ++i) ring_[fnv1a_64(node + "#" + std::to_string(i))] = node;
  }
  std::string locate(const std::string& key) const {
    if (ring_.empty()) return "";
    uint64_t h = fnv1a_64(key);
    auto it = ring_.lower_bound(h);
    return (it == ring_.end() ? ring_.begin() : it)->second;
  }
 private:
  int replicas_; std::map<uint64_t, std::string> ring_;
};
}
#endif
