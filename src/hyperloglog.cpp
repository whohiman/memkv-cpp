#include "memkv/hyperloglog.hpp"

#include <algorithm>
#include <cmath>

#include "memkv/hash_utils.hpp"

namespace memkv {

HyperLogLog::HyperLogLog(uint8_t precision)
    : precision_(precision < 4 ? 4 : (precision > 16 ? 16 : precision)),
      num_registers_(static_cast<size_t>(1) << precision_),
      registers_(num_registers_, 0) {}

void HyperLogLog::add(const std::string& item) {
  uint64_t h = murmur_mix64(fnv1a_64(item));
  size_t idx = static_cast<size_t>(h >> (64 - precision_));
  uint64_t w = (h << precision_) | (static_cast<uint64_t>(1) << (precision_ - 1));
  uint8_t rho = 1;
  while ((w & (static_cast<uint64_t>(1) << 63)) == 0 && rho < 64) {
    w <<= 1;
    ++rho;
  }
  if (rho > registers_[idx]) registers_[idx] = rho;
}

uint64_t HyperLogLog::count() const {
  double sum = 0.0;
  size_t zeros = 0;
  for (uint8_t r : registers_) {
    sum += std::pow(2.0, -static_cast<double>(r));
    if (r == 0) ++zeros;
  }
  double m = static_cast<double>(num_registers_);
  double alpha = (num_registers_ == 16) ? 0.673 : (num_registers_ == 32) ? 0.697 : (num_registers_ == 64) ? 0.709 : 0.7213 / (1.0 + 1.079 / m);
  double est = alpha * m * m / sum;
  if (est <= 2.5 * m && zeros > 0) {
    est = m * std::log(m / static_cast<double>(zeros));
  }
  return static_cast<uint64_t>(est + 0.5);
}

void HyperLogLog::merge(const HyperLogLog& other) {
  if (num_registers_ != other.num_registers_) return;
  for (size_t i = 0; i < num_registers_; ++i) {
    registers_[i] = std::max(registers_[i], other.registers_[i]);
  }
}

void HyperLogLog::clear() {
  std::fill(registers_.begin(), registers_.end(), 0);
}

}  // namespace memkv
