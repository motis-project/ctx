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
  std::chrono::steady_clock::time_point start_{
      std::chrono::steady_clock::now()};
};

extern CTX_ATTRIBUTE_TLS cancel_conditions* this_cancel_conditions;

cancel_conditions inherit_cancel_conditions();

void cancel_when(std::function<bool()> should_cancel);

void set_timeout(std::chrono::steady_clock::duration);
void reset_timeout_from_start(std::chrono::steady_clock::duration);

void throw_if_cancelled();

}  // namespace ctx
