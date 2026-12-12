#pragma once

#include <atomic>
#include <chrono>
#include <memory>
#include <stdexcept>

#include "ctx/thread_local.h"

namespace ctx {

struct cancelled_exception : public std::runtime_error {
  using std::runtime_error::runtime_error;
};

struct cancel_token {
  std::shared_ptr<std::atomic_bool const> cancelled_;
  std::chrono::steady_clock::time_point deadline_{
      std::chrono::steady_clock::time_point::max()};
};

extern CTX_ATTRIBUTE_TLS cancel_token* this_cancel_token;

void set_cancel_flag(std::shared_ptr<std::atomic_bool const>);

void set_timeout(std::chrono::steady_clock::duration);

void throw_if_cancelled();

}  // namespace ctx
