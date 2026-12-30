#ifndef MEMKV_NAMESPACE_PREFIX_HPP
#define MEMKV_NAMESPACE_PREFIX_HPP
#include <string>
namespace memkv {
class KeyNamespace {
 public:
  explicit KeyNamespace(const std::string& prefix) : prefix_(prefix) {}
  std::string key(const std::string& name) const { return prefix_ + ":" + name; }
 private:
  std::string prefix_;
};
}
#endif
