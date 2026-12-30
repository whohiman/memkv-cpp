#ifndef MEMKV_STRING_UTILS_HPP
#define MEMKV_STRING_UTILS_HPP

#include <cstdint>
#include <string>
#include <vector>

namespace memkv {
namespace strutil {

std::string trim(const std::string& s);
std::string to_lower(const std::string& s);
std::string to_upper(const std::string& s);
bool starts_with(const std::string& s, const std::string& prefix);
bool ends_with(const std::string& s, const std::string& suffix);
std::vector<std::string> split(const std::string& s, char delim);
std::string join(const std::vector<std::string>& items, const std::string& sep);
bool parse_i64(const std::string& s, int64_t& out);
bool parse_double(const std::string& s, double& out);
std::string escape_line(const std::string& s);
std::string unescape_line(const std::string& s);

}  // namespace strutil
}  // namespace memkv

#endif
