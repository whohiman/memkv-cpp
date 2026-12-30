#ifndef MEMKV_STRING_VIEW_COMPAT_HPP
#define MEMKV_STRING_VIEW_COMPAT_HPP
#include <cstddef>
#include <string>
namespace memkv {
struct StrSlice {
  const char* ptr; size_t len;
  StrSlice(const char* p, size_t l) : ptr(p), len(l) {}
  std::string to_string() const { return std::string(ptr, len); }
};
}
#endif
