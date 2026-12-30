#ifndef MEMKV_TTL_INDEX_HPP
#define MEMKV_TTL_INDEX_HPP

#include <cstdint>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

namespace memkv {

class TtlIndex {
 public:
  void set_expiry(const std::string& key, int64_t expire_at_ms);
  void remove(const std::string& key);
  bool has_expiry(const std::string& key) const;
  int64_t expiry_of(const std::string& key) const;
  bool is_expired(const std::string& key, int64_t now_ms) const;
  std::vector<std::string> pop_expired(int64_t now_ms);
  size_t size() const { return table_.size(); }

 private:
  struct Entry {
    int64_t expire_at_ms;
    std::string key;
    bool operator>(const Entry& o) const { return expire_at_ms > o.expire_at_ms; }
  };
  std::unordered_map<std::string, int64_t> table_;
  std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> heap_;
};

}  // namespace memkv

#endif
