#include "test_framework.hpp"
#include "memkv/sorted_set.hpp"
inline void run_test_zset() {
  memkv::SortedSet zs;
  ASSERT_TRUE(zs.add("alice", 10.0));
  ASSERT_TRUE(zs.add("bob", 5.0));
  ASSERT_TRUE(zs.add("carol", 20.0));
  ASSERT_EQ(zs.rank("bob"), static_cast<int64_t>(0));
  ASSERT_EQ(zs.rank("carol"), static_cast<int64_t>(2));
  zs.incr_by("bob", 30.0);
  auto r = zs.range(0, -1);
  ASSERT_EQ(r[0].first, std::string("alice"));
  ASSERT_EQ(r[2].first, std::string("bob"));
}
