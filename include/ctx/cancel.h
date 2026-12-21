#pragma once

#include <chrono>
#include <functional>
#include <stdexcept>

#include "ctx/thread_local.h"

namespace ctx {

struct cancelled_exception : public std::runtime_error {
  using std::runtime_error::runtime_error;
};

struct cancel_conditions {
  std::function<bool()> should_cancel_;
  std::chrono::steady_clock::time_point deadline_{
      std::chrono::steady_clock::time_point::max()};
};

extern CTX_ATTRIBUTE_TLS cancel_conditions* this_cancel_conditions;

cancel_conditions inherit_cancel_conditions();

void cancel_when(std::function<bool()> should_cancel);

void set_timeout(std::chrono::steady_clock::duration);

// set_timeout() for the current scope, restores the previous one at the end
struct [[nodiscard]] timeout {
  explicit timeout(std::chrono::steady_clock::duration);
  ~timeout();
  timeout(timeout const&) = delete;
  timeout& operator=(timeout const&) = delete;

  std::chrono::steady_clock::time_point previous_deadline_;
};

void throw_if_cancelled();

}  // namespace ctx
