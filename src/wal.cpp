#include "memkv/wal.hpp"

#include <fstream>

#include "memkv/crc32.hpp"
#include "memkv/string_utils.hpp"

namespace memkv {

WriteAheadLog::WriteAheadLog(const std::string& path) : path_(path) {}

Status WriteAheadLog::append(const std::vector<std::string>& args) {
  if (path_.empty() || args.empty()) return Status::ok();
  std::vector<std::string> escaped;
  escaped.reserve(args.size());
  for (const auto& a : args) escaped.push_back(strutil::escape_line(a));
  std::string payload = strutil::join(escaped, "\t");
  std::string line = crc32_hex(payload) + "|" + payload + "\n";

  std::ofstream out(path_.c_str(), std::ios::app | std::ios::binary);
  if (!out.is_open()) return Status::err(StatusCode::IoError, "failed to open WAL");
  out << line;
  return out.good() ? Status::ok() : Status::err(StatusCode::IoError, "failed to write WAL");
}

Status WriteAheadLog::replay(std::vector<std::vector<std::string>>& out_commands, uint64_t& corrupt_lines) const {
  out_commands.clear();
  corrupt_lines = 0;
  if (path_.empty()) return Status::ok();
  std::ifstream in(path_.c_str(), std::ios::binary);
  if (!in.is_open()) return Status::ok();

  std::string line;
  while (std::getline(in, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    size_t bar = line.find('|');
    if (bar == std::string::npos) {
      ++corrupt_lines;
      continue;
    }
    std::string checksum = line.substr(0, bar);
    std::string payload = line.substr(bar + 1);
    if (crc32_hex(payload) != checksum) {
      ++corrupt_lines;
      continue;
    }
    auto parts = strutil::split(payload, '\t');
    for (auto& p : parts) p = strutil::unescape_line(p);
    if (!parts.empty()) out_commands.push_back(parts);
  }
  return Status::ok();
}

Status WriteAheadLog::truncate() {
  if (path_.empty()) return Status::ok();
  std::ofstream out(path_.c_str(), std::ios::trunc | std::ios::binary);
  return out.is_open() ? Status::ok() : Status::err(StatusCode::IoError, "failed to truncate WAL");
}

}  // namespace memkv
