#include "test_framework.hpp"
#include "memkv/database.hpp"
inline void run_test_ttl() {
  memkv::FakeClock clk(1000);
  memkv::Database db(&clk);
  db.set("temp", "val", 2000);
  ASSERT_TRUE(db.exists("temp"));
  ASSERT_EQ(db.ttl_seconds("temp"), static_cast<int64_t>(2));
  clk.advance(2000);
  ASSERT_TRUE(!db.exists("temp"));
  ASSERT_EQ(db.ttl_seconds("temp"), static_cast<int64_t>(-2));
}
