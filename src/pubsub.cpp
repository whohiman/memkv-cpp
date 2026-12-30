#include "memkv/pubsub.hpp"

#include "memkv/glob.hpp"

namespace memkv {

size_t PubSubHub::subscribe(const std::string& channel, Handler handler) {
  auto& vec = channels_[channel];
  vec.push_back(handler);
  return vec.size();
}

size_t PubSubHub::psubscribe(const std::string& pattern, Handler handler) {
  auto& vec = patterns_[pattern];
  vec.push_back(handler);
  return vec.size();
}

size_t PubSubHub::publish(const std::string& channel, const std::string& payload) {
  history_.push_back({channel, payload});
  size_t delivered = 0;
  auto it = channels_.find(channel);
  if (it != channels_.end()) {
    for (const auto& fn : it->second) {
      fn(channel, payload);
      ++delivered;
    }
  }
  for (const auto& kv : patterns_) {
    if (glob_match(kv.first, channel)) {
      for (const auto& fn : kv.second) {
        fn(channel, payload);
        ++delivered;
      }
    }
  }
  return delivered;
}

}  // namespace memkv
