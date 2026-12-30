#ifndef MEMKV_KEYSPACE_NOTIFY_HPP
#define MEMKV_KEYSPACE_NOTIFY_HPP
#include <functional>
#include <string>
#include <vector>
namespace memkv {
class KeyspaceNotifier {
 public:
  using Callback = std::function<void(const std::string&, const std::string&)>;
  void on_event(Callback cb) { listeners_.push_back(cb); }
  void emit(const std::string& event, const std::string& key) {
    for (const auto& cb : listeners_) cb(event, key);
  }
 private:
  std::vector<Callback> listeners_;
};
}
#endif
