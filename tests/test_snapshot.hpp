#include "test_framework.hpp"
#include <cstdio>
#include "memkv/snapshot.hpp"
inline void run_test_snapshot() {
  std::string path = "_test_memkv.snap";
  memkv::Database d1;
  memkv::Status st = memkv::Status::ok();
  d1.set("s", "val");
  d1.rpush("l", "x", st);
  d1.hset("h", "f", "v", st);
  d1.sadd("t", "m", st);
  d1.zadd("z", 1.5, "p", st);
  ASSERT_TRUE(memkv::save_snapshot(d1, path).is_ok());
  memkv::Database d2;
  ASSERT_TRUE(memkv::load_snapshot(d2, path).is_ok());
  ASSERT_EQ(d2.db_size(), static_cast<size_t>(5));
  std::remove(path.c_str());
}
