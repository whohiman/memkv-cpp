#ifndef MEMKV_IDENTITY_CODEC_HPP
#define MEMKV_IDENTITY_CODEC_HPP
#include "memkv/codec_base.hpp"
namespace memkv {
class IdentityCodec : public Codec {
 public:
  std::string encode(const std::string& input) const override { return input; }
  std::string decode(const std::string& input) const override { return input; }
};
}
#endif
