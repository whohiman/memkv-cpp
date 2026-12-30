#include "memkv/resp.hpp"

#include "memkv/string_utils.hpp"

namespace memkv {
namespace resp {

std::string encode_simple_string(const std::string& s) { return "+" + s + "\r\n"; }
std::string encode_error(const std::string& msg) { return "-ERR " + msg + "\r\n"; }
std::string encode_integer(int64_t v) { return ":" + std::to_string(v) + "\r\n"; }
std::string encode_null() { return "$-1\r\n"; }

std::string encode_bulk_string(const std::string& s) {
  return "$" + std::to_string(s.size()) + "\r\n" + s + "\r\n";
}

std::string encode_array(const std::vector<std::string>& items) {
  std::string out = "*" + std::to_string(items.size()) + "\r\n";
  for (const auto& item : items) out += encode_bulk_string(item);
  return out;
}

bool decode_command_array(const std::string& raw, std::vector<std::string>& out_args) {
  out_args.clear();
  if (raw.empty() || raw[0] != '*') return false;
  size_t pos = raw.find("\r\n");
  if (pos == std::string::npos) return false;
  int64_t count = 0;
  if (!strutil::parse_i64(raw.substr(1, pos - 1), count) || count < 0) return false;
  pos += 2;
  for (int64_t i = 0; i < count; ++i) {
    if (pos >= raw.size() || raw[pos] != '$') return false;
    size_t len_end = raw.find("\r\n", pos);
    if (len_end == std::string::npos) return false;
    int64_t len = 0;
    if (!strutil::parse_i64(raw.substr(pos + 1, len_end - pos - 1), len) || len < 0) return false;
    pos = len_end + 2;
    if (pos + static_cast<size_t>(len) + 2 > raw.size()) return false;
    out_args.push_back(raw.substr(pos, static_cast<size_t>(len)));
    pos += static_cast<size_t>(len) + 2;
  }
  return true;
}

}  // namespace resp
}  // namespace memkv
