#ifndef MEMKV_PERCENTILE_HPP
#define MEMKV_PERCENTILE_HPP
#include <algorithm>
#include <vector>
namespace memkv {
inline double calc_percentile(std::vector<double> values, double p) {
  if (values.empty()) return 0.0;
  std::sort(values.begin(), values.end());
  size_t idx = static_cast<size_t>((p / 100.0) * (values.size() - 1));
  return values[idx];
}
}
#endif
