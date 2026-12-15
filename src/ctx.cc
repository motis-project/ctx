#include <algorithm>

#include "ctx/cancel.h"
#include "ctx/thread_local.h"

namespace ctx {

CTX_ATTRIBUTE_TLS void* this_op = nullptr;
CTX_ATTRIBUTE_TLS cancel_token* this_cancel_token = nullptr;

void set_cancel_check(std::function<bool()> is_cancelled) {
  if (this_cancel_token != nullptr) {
    this_cancel_token->is_cancelled_ = std::move(is_cancelled);
  }
}

void set_timeout(std::chrono::steady_clock::duration const timeout) {
  if (this_cancel_token != nullptr) {
    this_cancel_token->deadline_ =
        std::min(this_cancel_token->deadline_,
                 std::chrono::steady_clock::now() + timeout);
  }
}

void throw_if_cancelled() {
  if (this_cancel_token == nullptr) {
    return;
  }
  if (this_cancel_token->is_cancelled_ && this_cancel_token->is_cancelled_()) {
    throw cancelled_exception{"cancelled"};
  }
  if (std::chrono::steady_clock::now() >= this_cancel_token->deadline_) {
    throw cancelled_exception{"timeout"};
  }
}

}  // namespace ctx
