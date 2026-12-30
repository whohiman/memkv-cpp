#ifndef MEMKV_TOKEN_BUCKET_HPP
#define MEMKV_TOKEN_BUCKET_HPP
#include <algorithm>
#include <cstdint>
namespace memkv {
class TokenBucket {
 public:
  TokenBucket(double cap, double rate_per_sec, int64_t now_ms = 0)
      : cap_(cap), tokens_(cap), rate_(rate_per_sec), last_ms_(now_ms) {}
  bool take(double cost, int64_t now_ms) {
    double dt = static_cast<double>(now_ms - last_ms_) / 1000.0;
    if (dt > 0) { tokens_ = std::min(cap_, tokens_ + dt * rate_); last_ms_ = now_ms; }
    if (tokens_ >= cost) { tokens_ -= cost; return true; }
    return false;
  }
 private:
  double cap_, tokens_, rate_;
  int64_t last_ms_;
};
}
#endif
