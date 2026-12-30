#include "test_framework.hpp"
#include "memkv/database.hpp"
inline void run_test_hashes() {
  memkv::Database db;
  memkv::Status st = memkv::Status::ok();
  ASSERT_TRUE(db.hset("u:1", "name", "Ada", st));
  ASSERT_TRUE(!db.hset("u:1", "name", "Grace", st));
  std::string out;
  ASSERT_TRUE(db.hget("u:1", "name", out, st));
  ASSERT_EQ(out, std::string("Grace"));
  ASSERT_EQ(db.hlen("u:1", st), static_cast<size_t>(1));
  ASSERT_TRUE(db.hdel("u:1", "name", st));
  ASSERT_EQ(db.hlen("u:1", st), static_cast<size_t>(0));
}
