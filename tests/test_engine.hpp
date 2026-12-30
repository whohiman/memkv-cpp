#include "test_framework.hpp"
#include "memkv/engine.hpp"
inline void run_test_engine() {
  memkv::Engine eng;
  ASSERT_EQ(eng.execute_line("PING"), std::string("PONG"));
  ASSERT_EQ(eng.execute_line("SET x 10"), std::string("OK"));
  ASSERT_EQ(eng.execute_line("INCRBY x 5"), std::string("15"));
  ASSERT_EQ(eng.execute_line("MULTI"), std::string("OK"));
  ASSERT_EQ(eng.execute_line("SET y 1"), std::string("QUEUED"));
  ASSERT_EQ(eng.execute_line("GET y"), std::string("QUEUED"));
  ASSERT_EQ(eng.execute_line("EXEC"), std::string("OK\n1"));
  ASSERT_EQ(eng.execute_line("BF.ADD z"), std::string("1"));
  ASSERT_EQ(eng.execute_line("BF.EXISTS z"), std::string("1"));
}
