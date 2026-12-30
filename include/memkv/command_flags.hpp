#ifndef MEMKV_COMMAND_FLAGS_HPP
#define MEMKV_COMMAND_FLAGS_HPP
#include <cstdint>
namespace memkv {
enum CommandFlag : uint32_t { kCmdRead = 1, kCmdWrite = 2, kCmdAdmin = 4, kCmdPubSub = 8 };
}
#endif
