#include "test_framework.hpp"
#include "memkv/lfu_tracker.hpp"
inline void run_test_lfu() {
  memkv::LfuTracker lfu;
  lfu.touch("hot"); lfu.touch("hot"); lfu.touch("cold");
  std::string victim;
  ASSERT_TRUE(lfu.pop_least_used(victim));
  ASSERT_EQ(victim, std::string("cold"));
}
