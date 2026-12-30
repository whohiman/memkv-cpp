#include "memkv/snapshot.hpp"

#include <fstream>
#include <sstream>

#include "memkv/string_utils.hpp"
#include "memkv/version.hpp"

namespace memkv {

Status save_snapshot(const Database& db, const std::string& path) {
  std::ofstream out(path.c_str(), std::ios::trunc | std::ios::binary);
  if (!out.is_open()) return Status::err(StatusCode::IoError, "cannot open snapshot for write");
  out << "MEMKV " << kSnapshotMagicVersion << "\n";
  for (const auto& kv : db.raw_data()) {
    const std::string ek = strutil::escape_line(kv.first);
    const Value& v = kv.second;
    if (v.type == ValueType::String) {
      out << "S\t" << ek << "\t" << strutil::escape_line(v.str) << "\n";
    } else if (v.type == ValueType::List) {
      for (const auto& item : v.list) out << "L\t" << ek << "\t" << strutil::escape_line(item) << "\n";
    } else if (v.type == ValueType::Hash) {
      for (const auto& f : v.hash) {
        out << "H\t" << ek << "\t" << strutil::escape_line(f.first) << "\t" << strutil::escape_line(f.second) << "\n";
      }
    } else if (v.type == ValueType::Set) {
      for (const auto& m : v.set) out << "T\t" << ek << "\t" << strutil::escape_line(m) << "\n";
    } else if (v.type == ValueType::SortedSet) {
      for (const auto& p : v.zset.items()) {
        out << "Z\t" << ek << "\t" << p.second << "\t" << strutil::escape_line(p.first) << "\n";
      }
    }
  }
  return out.good() ? Status::ok() : Status::err(StatusCode::IoError, "snapshot write failed");
}

Status load_snapshot(Database& db, const std::string& path) {
  std::ifstream in(path.c_str(), std::ios::binary);
  if (!in.is_open()) return Status::err(StatusCode::IoError, "cannot open snapshot for read");
  std::string header;
  if (!std::getline(in, header) || !strutil::starts_with(header, "MEMKV ")) {
    return Status::err(StatusCode::CorruptData, "invalid snapshot header");
  }
  db.flush();
  std::string line;
  Status st = Status::ok();
  while (std::getline(in, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    auto parts = strutil::split(line, '\t');
    if (parts.size() < 3) continue;
    std::string kind = parts[0];
    std::string key = strutil::unescape_line(parts[1]);
    if (kind == "S") db.set(key, strutil::unescape_line(parts[2]));
    else if (kind == "L") db.rpush(key, strutil::unescape_line(parts[2]), st);
    else if (kind == "H" && parts.size() >= 4) db.hset(key, strutil::unescape_line(parts[2]), strutil::unescape_line(parts[3]), st);
    else if (kind == "T") db.sadd(key, strutil::unescape_line(parts[2]), st);
    else if (kind == "Z" && parts.size() >= 4) {
      double sc = 0.0;
      if (strutil::parse_double(parts[2], sc)) db.zadd(key, sc, strutil::unescape_line(parts[3]), st);
    }
  }
  return Status::ok();
}

}  // namespace memkv
