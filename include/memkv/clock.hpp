#ifndef MEMKV_CLOCK_HPP
#define MEMKV_CLOCK_HPP

#include <chrono>
#include <cstdint>

namespace memkv {

class Clock {
 public:
  virtual ~Clock() {}
  virtual int64_t now_ms() const = 0;
};

class SystemClock : public Clock {
 public:
  int64_t now_ms() const override {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
  }
};

class FakeClock : public Clock {
 public:
  explicit FakeClock(int64_t initial_ms = 0) : now_(initial_ms) {}
  int64_t now_ms() const override { return now_; }
  void advance(int64_t delta_ms) { now_ += delta_ms; }
  void set(int64_t value_ms) { now_ = value_ms; }

 private:
  int64_t now_;
};

}  // namespace memkv

#endif
