#pragma once

#include <chrono>
#include <functional>
#include <stdexcept>

#include "ctx/thread_local.h"

namespace ctx {

struct cancelled_exception : public std::runtime_error {
  using std::runtime_error::runtime_error;
};

struct cancel_token {
  std::function<bool()> is_cancelled_;
  std::chrono::steady_clock::time_point deadline_{
      std::chrono::steady_clock::time_point::max()};
};

extern CTX_ATTRIBUTE_TLS cancel_token* this_cancel_token;

void set_cancel_check(std::function<bool()>);

void set_timeout(std::chrono::steady_clock::duration);

void throw_if_cancelled();

}  // namespace ctx
