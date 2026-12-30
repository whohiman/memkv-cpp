#ifndef MEMKV_MOVING_AVG_HPP
#define MEMKV_MOVING_AVG_HPP
#include <cstddef>
#include <deque>
namespace memkv {
class MovingAverage {
 public:
  explicit MovingAverage(size_t window) : window_(window == 0 ? 1 : window), sum_(0.0) {}
  double add(double x) {
    samples_.push_back(x); sum_ += x;
    if (samples_.size() > window_) { sum_ -= samples_.front(); samples_.pop_front(); }
    return sum_ / static_cast<double>(samples_.size());
  }
 private:
  size_t window_; std::deque<double> samples_; double sum_;
};
}
#endif
