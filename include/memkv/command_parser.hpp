#ifndef MEMKV_COMMAND_PARSER_HPP
#define MEMKV_COMMAND_PARSER_HPP

#include <string>
#include <vector>

namespace memkv {

std::vector<std::string> tokenize_command(const std::string& line);

}  // namespace memkv

#endif
