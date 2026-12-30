#ifndef MEMKV_RESP_HPP
#define MEMKV_RESP_HPP

#include <cstdint>
#include <string>
#include <vector>

namespace memkv {
namespace resp {

std::string encode_simple_string(const std::string& s);
std::string encode_error(const std::string& msg);
std::string encode_integer(int64_t v);
std::string encode_bulk_string(const std::string& s);
std::string encode_null();
std::string encode_array(const std::vector<std::string>& items);
bool decode_command_array(const std::string& raw, std::vector<std::string>& out_args);

}  // namespace resp
}  // namespace memkv

#endif
