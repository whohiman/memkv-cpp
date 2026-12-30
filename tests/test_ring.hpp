#include "test_framework.hpp"
#include "memkv/ring_buffer.hpp"
inline void run_test_ring() {
  memkv::RingBuffer<int> rb(3);
  rb.push(1); rb.push(2); rb.push(3); rb.push(4);
  auto snap = rb.snapshot();
  ASSERT_EQ(snap.size(), static_cast<size_t>(3));
  ASSERT_EQ(snap[0], 2);
  ASSERT_EQ(snap[2], 4);
}
