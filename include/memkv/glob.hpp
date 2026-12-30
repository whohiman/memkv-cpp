#ifndef MEMKV_GLOB_HPP
#define MEMKV_GLOB_HPP

#include <string>

namespace memkv {

bool glob_match(const std::string& pattern, const std::string& text);

}  // namespace memkv

#endif
