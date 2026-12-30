#include "test_framework.hpp"
#include "memkv/database.hpp"
inline void run_test_lists() {
  memkv::Database db;
  memkv::Status st = memkv::Status::ok();
  db.rpush("q", "b", st);
  db.lpush("q", "a", st);
  db.rpush("q", "c", st);
  ASSERT_EQ(db.llen("q", st), static_cast<size_t>(3));
  auto all = db.lrange("q", 0, -1, st);
  ASSERT_EQ(all[0], std::string("a"));
  ASSERT_EQ(all[2], std::string("c"));
  std::string out;
  ASSERT_TRUE(db.lpop("q", out, st)); ASSERT_EQ(out, std::string("a"));
  ASSERT_TRUE(db.rpop("q", out, st)); ASSERT_EQ(out, std::string("c"));
}
