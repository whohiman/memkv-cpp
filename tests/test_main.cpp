#include <iostream>

#include "test_bloom.hpp"
#include "test_config.hpp"
#include "test_crc32.hpp"
#include "test_engine.hpp"
#include "test_eviction.hpp"
#include "test_glob.hpp"
#include "test_hash_utils.hpp"
#include "test_hashes.hpp"
#include "test_hll.hpp"
#include "test_lfu.hpp"
#include "test_lists.hpp"
#include "test_parser.hpp"
#include "test_pubsub.hpp"
#include "test_resp.hpp"
#include "test_ring.hpp"
#include "test_sets.hpp"
#include "test_snapshot.hpp"
#include "test_string_utils.hpp"
#include "test_strings.hpp"
#include "test_ttl.hpp"
#include "test_wal.hpp"
#include "test_extras.hpp"
#include "test_zset.hpp"

int main() {
  run_test_string_utils();
  run_test_crc32();
  run_test_glob();
  run_test_hash_utils();
  run_test_strings();
  run_test_lists();
  run_test_hashes();
  run_test_sets();
  run_test_zset();
  run_test_ttl();
  run_test_eviction();
  run_test_lfu();
  run_test_bloom();
  run_test_hll();
  run_test_ring();
  run_test_resp();
  run_test_wal();
  run_test_snapshot();
  run_test_pubsub();
  run_test_config();
  run_test_parser();
  run_test_engine();
  run_test_extras();

  std::cout << "Ran " << memkv_test::checks() << " assertions, "
            << memkv_test::failures() << " failures.\n";
  return memkv_test::failures() == 0 ? 0 : 1;
}
