#ifndef MEMKV_VERSION_INFO_HPP
#define MEMKV_VERSION_INFO_HPP
#include <string>
#include "memkv/version.hpp"
namespace memkv {
inline std::string version_banner() { return std::string(kEngineName) + " v" + kVersion + " (C++14)"; }
}
#endif
