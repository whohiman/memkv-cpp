#include "test_framework.hpp"
#include "memkv/hyperloglog.hpp"
inline void run_test_hll() {
  memkv::HyperLogLog hll(10);
  for (int i = 0; i < 200; ++i) hll.add("item_" + std::to_string(i));
  uint64_t est = hll.count();
  ASSERT_TRUE(est > 140 && est < 260);
}
