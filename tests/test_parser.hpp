#include "test_framework.hpp"
#include "memkv/command_parser.hpp"
inline void run_test_parser() {
  auto toks = memkv::tokenize_command("SET greeting \"hello world\"");
  ASSERT_EQ(toks.size(), static_cast<size_t>(3));
  ASSERT_EQ(toks[2], std::string("hello world"));
}
