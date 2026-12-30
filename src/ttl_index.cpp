#include "memkv/ttl_index.hpp"

namespace memkv {

void TtlIndex::set_expiry(const std::string& key, int64_t expire_at_ms) {
  table_[key] = expire_at_ms;
  heap_.push({expire_at_ms, key});
}

void TtlIndex::remove(const std::string& key) {
  table_.erase(key);
}

bool TtlIndex::has_expiry(const std::string& key) const {
  return table_.find(key) != table_.end();
}

int64_t TtlIndex::expiry_of(const std::string& key) const {
  auto it = table_.find(key);
  return it == table_.end() ? -1 : it->second;
}

bool TtlIndex::is_expired(const std::string& key, int64_t now_ms) const {
  auto it = table_.find(key);
  return it != table_.end() && now_ms >= it->second;
}

std::vector<std::string> TtlIndex::pop_expired(int64_t now_ms) {
  std::vector<std::string> expired;
  while (!heap_.empty() && heap_.top().expire_at_ms <= now_ms) {
    Entry top = heap_.top();
    heap_.pop();
    auto it = table_.find(top.key);
    if (it != table_.end() && it->second == top.expire_at_ms) {
      table_.erase(it);
      expired.push_back(top.key);
    }
  }
  return expired;
}

}  // namespace memkv
