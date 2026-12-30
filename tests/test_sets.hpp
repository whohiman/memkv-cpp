#include "test_framework.hpp"
#include "memkv/database.hpp"
inline void run_test_sets() {
  memkv::Database db;
  memkv::Status st = memkv::Status::ok();
  ASSERT_TRUE(db.sadd("tags", "cpp", st));
  ASSERT_TRUE(!db.sadd("tags", "cpp", st));
  ASSERT_TRUE(db.sadd("tags", "db", st));
  ASSERT_EQ(db.scard("tags", st), static_cast<size_t>(2));
  ASSERT_TRUE(db.sismember("tags", "cpp", st));
  ASSERT_TRUE(db.srem("tags", "cpp", st));
  ASSERT_EQ(db.scard("tags", st), static_cast<size_t>(1));
}
