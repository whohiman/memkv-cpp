#include "test_framework.hpp"
#include "memkv/config.hpp"
inline void run_test_config() {
  memkv::Config cfg;
  ASSERT_TRUE(cfg.parse_line("max_keys = 500"));
  ASSERT_TRUE(cfg.parse_line("eviction_policy = lfu"));
  ASSERT_EQ(cfg.max_keys, static_cast<size_t>(500));
  ASSERT_TRUE(cfg.eviction_policy == memkv::EvictionPolicy::Lfu);
}
