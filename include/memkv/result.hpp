#ifndef MEMKV_RESULT_HPP
#define MEMKV_RESULT_HPP
#include "memkv/status.hpp"
namespace memkv {
template <typename T>
struct Result {
  Status status;
  T value;
  bool ok() const { return status.is_ok(); }
};
}
#endif
