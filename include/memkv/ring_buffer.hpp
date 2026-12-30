#ifndef MEMKV_RING_BUFFER_HPP
#define MEMKV_RING_BUFFER_HPP

#include <cstddef>
#include <deque>
#include <vector>

namespace memkv {

template <typename T>
class RingBuffer {
 public:
  explicit RingBuffer(size_t capacity = 64) : capacity_(capacity) {}

  void push(const T& item) {
    if (capacity_ == 0) return;
    if (data_.size() >= capacity_) data_.pop_front();
    data_.push_back(item);
  }

  std::vector<T> snapshot() const {
    return std::vector<T>(data_.begin(), data_.end());
  }

  size_t size() const { return data_.size(); }
  void clear() { data_.clear(); }

 private:
  size_t capacity_;
  std::deque<T> data_;
};

}  // namespace memkv

#endif
