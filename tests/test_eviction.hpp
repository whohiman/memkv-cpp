#include "test_framework.hpp"
#include "memkv/database.hpp"
inline void run_test_eviction() {
  memkv::FakeClock clk(0);
  memkv::Database db(&clk, 2, memkv::EvictionPolicy::Lru);
  db.set("a", "1");
  db.set("b", "2");
  std::string out;
  db.get("a", out);
  db.set("c", "3");
  ASSERT_TRUE(db.exists("a"));
  ASSERT_TRUE(!db.exists("b"));
  ASSERT_TRUE(db.exists("c"));
  ASSERT_EQ(db.stats().evicted_keys, static_cast<uint64_t>(1));
}
