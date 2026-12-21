#include <algorithm>

#include "ctx/cancel.h"
#include "ctx/thread_local.h"

namespace ctx {

CTX_ATTRIBUTE_TLS void* this_op = nullptr;
CTX_ATTRIBUTE_TLS cancel_conditions* this_cancel_conditions = nullptr;

cancel_conditions inherit_cancel_conditions() {
  return this_cancel_conditions == nullptr ? cancel_conditions{}
                                           : *this_cancel_conditions;
}

void cancel_when(std::function<bool()> should_cancel) {
  if (this_cancel_conditions != nullptr) {
    this_cancel_conditions->should_cancel_ = std::move(should_cancel);
  }
}

void set_timeout(std::chrono::steady_clock::duration const timeout) {
  if (this_cancel_conditions != nullptr) {
    this_cancel_conditions->deadline_ =
        std::min(this_cancel_conditions->deadline_,
                 std::chrono::steady_clock::now() + timeout);
  }
}

timeout::timeout(std::chrono::steady_clock::duration const timeout) {
  if (this_cancel_conditions != nullptr) {
    previous_deadline_ = this_cancel_conditions->deadline_;
    set_timeout(timeout);
  }
}

timeout::~timeout() {
  if (this_cancel_conditions != nullptr) {
    this_cancel_conditions->deadline_ = previous_deadline_;
  }
}

void throw_if_cancelled() {
  if (this_cancel_conditions == nullptr) {
    return;
  }
  if (this_cancel_conditions->should_cancel_ &&
      this_cancel_conditions->should_cancel_()) {
    throw cancelled_exception{"cancelled"};
  }
  if (std::chrono::steady_clock::now() >= this_cancel_conditions->deadline_) {
    throw cancelled_exception{"timeout"};
  }
}

}  // namespace ctx
