#ifndef MEMKV_WAL_HPP
#define MEMKV_WAL_HPP

#include <cstdint>
#include <string>
#include <vector>

#include "memkv/status.hpp"

namespace memkv {

class WriteAheadLog {
 public:
  explicit WriteAheadLog(const std::string& path = "");
  void set_path(const std::string& path) { path_ = path; }
  const std::string& path() const { return path_; }
  bool enabled() const { return !path_.empty(); }

  Status append(const std::vector<std::string>& args);
  Status replay(std::vector<std::vector<std::string>>& out_commands, uint64_t& corrupt_lines) const;
  Status truncate();

 private:
  std::string path_;
};

}  // namespace memkv

#endif
