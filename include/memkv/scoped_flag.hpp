#ifndef MEMKV_SCOPED_FLAG_HPP
#define MEMKV_SCOPED_FLAG_HPP
namespace memkv {
class ScopedFlag {
 public:
  explicit ScopedFlag(bool& f) : flag_(f) { flag_ = true; }
  ~ScopedFlag() { flag_ = false; }
 private:
  bool& flag_;
};
}
#endif
