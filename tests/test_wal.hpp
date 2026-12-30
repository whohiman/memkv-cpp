#include "test_framework.hpp"
#include <cstdio>
#include <fstream>
#include "memkv/wal.hpp"
inline void run_test_wal() {
  std::string path = "_test_memkv.wal";
  std::remove(path.c_str());
  memkv::WriteAheadLog wal(path);
  ASSERT_TRUE(wal.append({"SET", "k1", "hello world"}).is_ok());
  std::ofstream bad(path.c_str(), std::ios::app);
  bad << "deadbeef|CORRUPT\n";
  bad.close();
  std::vector<std::vector<std::string>> cmds;
  uint64_t corrupt = 0;
  ASSERT_TRUE(wal.replay(cmds, corrupt).is_ok());
  ASSERT_EQ(cmds.size(), static_cast<size_t>(1));
  ASSERT_EQ(corrupt, static_cast<uint64_t>(1));
  std::remove(path.c_str());
}
