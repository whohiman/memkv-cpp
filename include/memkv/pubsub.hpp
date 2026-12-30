#ifndef MEMKV_PUBSUB_HPP
#define MEMKV_PUBSUB_HPP

#include <cstdint>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

namespace memkv {

struct PublishedMessage {
  std::string channel;
  std::string payload;
};

class PubSubHub {
 public:
  using Handler = std::function<void(const std::string&, const std::string&)>;

  size_t subscribe(const std::string& channel, Handler handler);
  size_t psubscribe(const std::string& pattern, Handler handler);
  size_t publish(const std::string& channel, const std::string& payload);
  size_t channel_count() const { return channels_.size(); }
  const std::vector<PublishedMessage>& history() const { return history_; }

 private:
  std::unordered_map<std::string, std::vector<Handler>> channels_;
  std::unordered_map<std::string, std::vector<Handler>> patterns_;
  std::vector<PublishedMessage> history_;
};

}  // namespace memkv

#endif
