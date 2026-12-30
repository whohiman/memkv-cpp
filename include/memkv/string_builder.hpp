#ifndef MEMKV_STRING_BUILDER_HPP
#define MEMKV_STRING_BUILDER_HPP
#include <string>
namespace memkv {
class StringBuilder {
 public:
  StringBuilder& append(const std::string& s) { buf_ += s; return *this; }
  StringBuilder& append_line(const std::string& s) { buf_ += s; buf_ += '\n'; return *this; }
  std::string str() const { return buf_; }
 private:
  std::string buf_;
};
}
#endif
