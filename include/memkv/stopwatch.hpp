#ifndef MEMKV_STOPWATCH_HPP
#define MEMKV_STOPWATCH_HPP
#include <chrono>
namespace memkv {
class Stopwatch {
 public:
  Stopwatch() : start_(std::chrono::steady_clock::now()) {}
  double elapsed_ms() const {
    auto now = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(now - start_).count() / 1000.0;
  }
  void reset() { start_ = std::chrono::steady_clock::now(); }
 private:
  std::chrono::steady_clock::time_point start_;
};
}
#endif
