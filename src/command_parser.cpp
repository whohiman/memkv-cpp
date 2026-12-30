#include "memkv/command_parser.hpp"

#include <cctype>

namespace memkv {

std::vector<std::string> tokenize_command(const std::string& line) {
  std::vector<std::string> tokens;
  size_t i = 0;
  while (i < line.size()) {
    while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i]))) ++i;
    if (i >= line.size()) break;
    std::string tok;
    if (line[i] == '"' || line[i] == '\'') {
      char quote = line[i++];
      while (i < line.size() && line[i] != quote) {
        if (line[i] == '\\' && i + 1 < line.size()) {
          ++i;
          tok += line[i++];
        } else {
          tok += line[i++];
        }
      }
      if (i < line.size() && line[i] == quote) ++i;
    } else {
      while (i < line.size() && !std::isspace(static_cast<unsigned char>(line[i]))) {
        tok += line[i++];
      }
    }
    tokens.push_back(tok);
  }
  return tokens;
}

}  // namespace memkv
