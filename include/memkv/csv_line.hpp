#ifndef MEMKV_CSV_LINE_HPP
#define MEMKV_CSV_LINE_HPP
#include <string>
#include <vector>
#include "memkv/string_utils.hpp"
namespace memkv {
inline std::string to_csv_row(const std::vector<std::string>& cols) { return strutil::join(cols, ","); }
}
#endif
