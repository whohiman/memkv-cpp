#ifndef MEMKV_KV_PAIR_HPP
#define MEMKV_KV_PAIR_HPP
#include <string>
namespace memkv {
struct KvPair { std::string key; std::string value; };
}
#endif
