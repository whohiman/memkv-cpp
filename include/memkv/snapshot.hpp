#ifndef MEMKV_SNAPSHOT_HPP
#define MEMKV_SNAPSHOT_HPP

#include <string>

#include "memkv/database.hpp"
#include "memkv/status.hpp"

namespace memkv {

Status save_snapshot(const Database& db, const std::string& path);
Status load_snapshot(Database& db, const std::string& path);

}  // namespace memkv

#endif
