#include "test_framework.hpp"
#include "memkv/pubsub.hpp"
inline void run_test_pubsub() {
  memkv::PubSubHub hub;
  int count = 0;
  hub.subscribe("news", [&](const std::string&, const std::string&) { ++count; });
  hub.psubscribe("ne*", [&](const std::string&, const std::string&) { ++count; });
  ASSERT_EQ(hub.publish("news", "hi"), static_cast<size_t>(2));
  ASSERT_EQ(count, 2);
}
