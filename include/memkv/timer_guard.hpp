#ifndef MEMKV_TIMER_GUARD_HPP
#define MEMKV_TIMER_GUARD_HPP
#include "memkv/stopwatch.hpp"
namespace memkv {
class TimerGuard {
 public:
  explicit TimerGuard(double& out_ms) : out_ms_(out_ms) {}
  ~TimerGuard() { out_ms_ = sw_.elapsed_ms(); }
 private:
  double& out_ms_; Stopwatch sw_;
};
}
#endif
