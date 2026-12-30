#ifndef MEMKV_CODEC_BASE_HPP
#define MEMKV_CODEC_BASE_HPP
#include <string>
namespace memkv {
class Codec {
 public:
  virtual ~Codec() {}
  virtual std::string encode(const std::string& input) const = 0;
  virtual std::string decode(const std::string& input) const = 0;
};
}
#endif
