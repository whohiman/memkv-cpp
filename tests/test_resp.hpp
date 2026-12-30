#include "test_framework.hpp"
#include "memkv/resp.hpp"
inline void run_test_resp() {
  std::string enc = memkv::resp::encode_array({"SET", "foo", "bar"});
  std::vector<std::string> out;
  ASSERT_TRUE(memkv::resp::decode_command_array(enc, out));
  ASSERT_EQ(out.size(), static_cast<size_t>(3));
  ASSERT_EQ(out[2], std::string("bar"));
  ASSERT_EQ(memkv::resp::encode_null(), std::string("$-1\r\n"));
}
