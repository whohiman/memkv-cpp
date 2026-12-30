#ifndef MEMKV_TEST_EXTRAS_HPP
#define MEMKV_TEST_EXTRAS_HPP
#include "test_framework.hpp"
#include "memkv/ascii_table.hpp"
#include "memkv/backoff.hpp"
#include "memkv/batch_writer.hpp"
#include "memkv/bit_ops.hpp"
#include "memkv/byte_order.hpp"
#include "memkv/bytes_fmt.hpp"
#include "memkv/checksum_line.hpp"
#include "memkv/consistent_hash.hpp"
#include "memkv/count_min_sketch.hpp"
#include "memkv/counter_map.hpp"
#include "memkv/duration.hpp"
#include "memkv/hex.hpp"
#include "memkv/id_gen.hpp"
#include "memkv/key_validator.hpp"
#include "memkv/lru_cache.hpp"
#include "memkv/moving_avg.hpp"
#include "memkv/namespace_prefix.hpp"
#include "memkv/percentile.hpp"
#include "memkv/prefix_tree.hpp"
#include "memkv/rate_info.hpp"
#include "memkv/rle_codec.hpp"
#include "memkv/safe_math.hpp"
#include "memkv/scan_cursor.hpp"
#include "memkv/scoped_flag.hpp"
#include "memkv/set_ops.hpp"
#include "memkv/sliding_window.hpp"
#include "memkv/string_builder.hpp"
#include "memkv/token_bucket.hpp"
#include "memkv/varint.hpp"

inline void run_test_extras() {
  std::string bits; memkv::set_bit(bits, 3, true); memkv::set_bit(bits, 9, true);
  ASSERT_TRUE(memkv::get_bit(bits, 3)); ASSERT_EQ(memkv::bit_count(bits), static_cast<size_t>(2));
  std::string vi; memkv::encode_varint(300, vi); size_t vp = 0; uint64_t vv = 0;
  ASSERT_TRUE(memkv::decode_varint(vi, vp, vv)); ASSERT_EQ(vv, static_cast<uint64_t>(300));
  std::string be; memkv::append_u32_be(be, 0x12345678U);
  ASSERT_EQ(memkv::read_u32_be(be.data()), 0x12345678U);
  ASSERT_EQ(memkv::to_hex("ab"), std::string("6162"));
  memkv::SlidingWindowCounter sw(1000); ASSERT_EQ(sw.record(100), static_cast<size_t>(1)); ASSERT_EQ(sw.record(1200), static_cast<size_t>(1));
  memkv::TokenBucket tb(2.0, 1.0, 0); ASSERT_TRUE(tb.take(2.0, 0)); ASSERT_TRUE(!tb.take(1.0, 0)); ASSERT_TRUE(tb.take(1.0, 1000));
  memkv::MovingAverage ma(2); ma.add(10.0); ASSERT_EQ(ma.add(20.0), 15.0);
  memkv::PrefixTree tr; tr.insert("cat"); tr.insert("car"); ASSERT_TRUE(tr.contains("cat")); ASSERT_EQ(tr.with_prefix("ca").size(), static_cast<size_t>(2));
  memkv::ConsistentHashRing chr; chr.add_node("n1"); chr.add_node("n2"); ASSERT_TRUE(!chr.locate("k").empty());
  memkv::CountMinSketch cms; cms.add("x", 5); ASSERT_TRUE(cms.estimate("x") >= 5);
  ASSERT_TRUE(memkv::is_valid_key("ok")); ASSERT_EQ(memkv::seconds_to_ms(2), static_cast<int64_t>(2000));
  memkv::RleCodec rle; ASSERT_EQ(rle.decode(rle.encode("aaabbbcc")), std::string("aaabbbcc"));
  std::string body; ASSERT_TRUE(memkv::verify_line(memkv::seal_line("hello"), body)); ASSERT_EQ(body, std::string("hello"));
  auto pg = memkv::paginate_keys({"a", "b", "c"}, 0, 2); ASSERT_EQ(pg.keys.size(), static_cast<size_t>(2)); ASSERT_EQ(pg.next_cursor, static_cast<size_t>(2));
  ASSERT_EQ(memkv::sorted_union({"a", "b"}, {"b", "c"}).size(), static_cast<size_t>(3));
  ASSERT_EQ(memkv::sorted_intersect({"a", "b"}, {"b", "c"}).size(), static_cast<size_t>(1));
  memkv::Database db; memkv::mset(db, {{"m1", "v1"}, {"m2", "v2"}}); ASSERT_EQ(memkv::mget(db, {"m1", "m2"})[1], std::string("v2"));
  int64_t s = 0; ASSERT_TRUE(memkv::safe_add_i64(10, 20, s)); ASSERT_EQ(s, static_cast<int64_t>(30));
  ASSERT_EQ(memkv::exp_backoff_ms(2, 10, 100), static_cast<int64_t>(40));
  bool fl = false; { memkv::ScopedFlag g(fl); ASSERT_TRUE(fl); } ASSERT_TRUE(!fl);
  memkv::SimpleLruCache<int> lc(2); lc.put("a", 1); lc.put("b", 2); int lv = 0; ASSERT_TRUE(lc.get("a", lv));
  memkv::CounterMap cm; ASSERT_EQ(cm.inc("req"), static_cast<uint64_t>(1));
  memkv::SequenceIdGen gen; ASSERT_EQ(gen.next_str("k"), std::string("k1"));
  ASSERT_EQ(memkv::calc_percentile({1, 2, 3, 4, 5}, 50), 3.0);
  ASSERT_TRUE(memkv::ops_per_sec(1000, 1000.0) == 1000.0);
  ASSERT_EQ(memkv::KeyNamespace("app").key("x"), std::string("app:x"));
  memkv::StringBuilder sb; sb.append("a").append("b"); ASSERT_EQ(sb.str(), std::string("ab"));
  ASSERT_TRUE(!memkv::format_bytes(2048).empty());
}
#endif
