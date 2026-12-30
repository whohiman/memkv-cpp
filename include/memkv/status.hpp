#ifndef MEMKV_STATUS_HPP
#define MEMKV_STATUS_HPP

#include <string>

namespace memkv {

enum class StatusCode {
  Ok,
  NotFound,
  WrongType,
  InvalidArgument,
  IoError,
  CorruptData,
  SyntaxError
};

struct Status {
  StatusCode code;
  std::string message;

  static Status ok() { return {StatusCode::Ok, ""}; }
  static Status err(StatusCode c, const std::string& msg) { return {c, msg}; }
  bool is_ok() const { return code == StatusCode::Ok; }
};

}  // namespace memkv

#endif
