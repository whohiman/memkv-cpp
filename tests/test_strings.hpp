#include "test_framework.hpp"
#include "memkv/database.hpp"
inline void run_test_strings() {
  memkv::Database db;
  memkv::Status st = memkv::Status::ok();
  db.set("k", "v");
  std::string out;
  ASSERT_TRUE(db.get("k", out));
  ASSERT_EQ(out, std::string("v"));
  ASSERT_TRUE(!db.setnx("k", "v2"));
  ASSERT_EQ(db.append_str("k", "!", st), static_cast<size_t>(2));
  int64_t n = 0;
  ASSERT_TRUE(db.incr_by("cnt", 5, n, st));
  ASSERT_EQ(n, static_cast<int64_t>(5));
  ASSERT_TRUE(db.rename("k", "k2", st));
  ASSERT_TRUE(db.exists("k2"));
  ASSERT_TRUE(db.del("k2"));
}
