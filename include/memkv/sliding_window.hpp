#ifndef MEMKV_SLIDING_WINDOW_HPP
#define MEMKV_SLIDING_WINDOW_HPP
#include <cstdint>
#include <deque>
namespace memkv {
class SlidingWindowCounter {
 public:
  explicit SlidingWindowCounter(int64_t window_ms) : window_ms_(window_ms) {}
  size_t record(int64_t now_ms) {
    events_.push_back(now_ms);
    prune(now_ms);
    return events_.size();
  }
  size_t count(int64_t now_ms) { prune(now_ms); return events_.size(); }
 private:
  void prune(int64_t now_ms) {
    while (!events_.empty() && now_ms - events_.front() >= window_ms_) events_.pop_front();
  }
  int64_t window_ms_;
  std::deque<int64_t> events_;
};
}
#endif
