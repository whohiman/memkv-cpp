#include <chrono>
#include <iostream>
#include <string>

#include "memkv/engine.hpp"
#include "memkv/string_utils.hpp"
#include "memkv/version.hpp"

int main(int argc, char** argv) {
  memkv::Config cfg;
  memkv::Engine engine(cfg);

  if (argc >= 2 && std::string(argv[1]) == "--version") {
    std::cout << memkv::kEngineName << " " << memkv::kVersion << "\n";
    return 0;
  }
  if (argc >= 3 && std::string(argv[1]) == "--eval") {
    std::cout << engine.execute_line(argv[2]) << "\n";
    return 0;
  }
  if (argc >= 2 && std::string(argv[1]) == "--bench") {
    int n = 10000;
    if (argc >= 3) n = std::atoi(argv[2]);
    auto t0 = std::chrono::steady_clock::now();
    for (int i = 0; i < n; ++i) {
      engine.db().set("k:" + std::to_string(i), "value_" + std::to_string(i));
    }
    std::string out;
    for (int i = 0; i < n; ++i) {
      engine.db().get("k:" + std::to_string(i), out);
    }
    auto t1 = std::chrono::steady_clock::now();
    double ms = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count() / 1000.0;
    std::cout << "Benchmarked " << (n * 2) << " ops in " << ms << " ms\n";
    return 0;
  }

  std::string line;
  while (std::getline(std::cin, line)) {
    std::string trimmed = memkv::strutil::trim(line);
    if (trimmed.empty()) continue;
    if (trimmed == "QUIT" || trimmed == "EXIT" || trimmed == "quit" || trimmed == "exit") break;
    std::cout << engine.execute_line(trimmed) << "\n";
  }
  return 0;
}
