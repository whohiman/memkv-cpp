#ifndef MEMKV_RLE_CODEC_HPP
#define MEMKV_RLE_CODEC_HPP
#include <string>
#include "memkv/codec_base.hpp"
namespace memkv {
class RleCodec : public Codec {
 public:
  std::string encode(const std::string& input) const override {
    std::string out;
    for (size_t i = 0; i < input.size();) {
      char c = input[i]; size_t j = i;
      while (j < input.size() && input[j] == c && (j - i) < 255) ++j;
      out.push_back(static_cast<char>(j - i)); out.push_back(c); i = j;
    }
    return out;
  }
  std::string decode(const std::string& input) const override {
    std::string out;
    for (size_t i = 0; i + 1 < input.size(); i += 2) out.append(static_cast<unsigned char>(input[i]), input[i + 1]);
    return out;
  }
};
}
#endif
