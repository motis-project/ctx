#pragma once

#include <cinttypes>
#include <functional>
#include <memory>
#include <mutex>

#include "boost/context/detail/fcontext.hpp"

#include "ctx/access_t.h"
#include "ctx/cancel.h"
#include "ctx/op_id.h"
#include "ctx/res_id_t.h"
#include "ctx/stack_manager.h"
#include "ctx/thread_local.h"
#include "ctx_config.h"

#ifdef CTX_ENABLE_ASAN
extern "C" {
void __sanitizer_start_switch_fiber(void** fake_stack_save, const void* bottom,
                                    size_t size);
void __sanitizer_finish_switch_fiber(void* fake_stack_save,
                                     const void** bottom_old, size_t* size_old);
}
#endif

namespace ctx {

using boost::context::detail::fcontext_t;
using fcontext_transfer_t = boost::context::detail::transfer_t;
using boost::context::detail::jump_fcontext;
using boost::context::detail::make_fcontext;

template <typename Data>
struct scheduler;

enum class transition { RESUME, SUSPEND, ENQUEUE, ACTIVATE, DEACTIVATE, FIN };

template <typename Data>
struct operation : public std::enable_shared_from_this<operation<Data>> {
  operation(Data, std::function<void()>, scheduler<Data>&, op_id);
  ~operation();

  void enter_op_start_switch();
  void enter_op_finish_switch();
  void exit_op_start_switch(bool finished);
  void exit_op_finish_switch();

  void on_transition(transition t, op_id const& id = op_id());
  void resume();
  void suspend(bool finished);
  void start();
  void init();
  intptr_t me() const;

#ifdef CTX_ENABLE_ASAN
  void* fake_stack_;
  void* main_fake_stack_;
  void const* bottom_old_;
  size_t size_old_;
#endif

  op_id id_;
  Data data_;
  cancel_conditions cancel_conditions_;

  stack_handle stack_;
  fcontext_t op_ctx_;
  fcontext_t main_ctx_;

  scheduler<Data>& sched_;
  std::function<void()> fn_;

  std::mutex state_mutex_;
  bool running_;
  bool reschedule_;
  bool finished_;
};

extern CTX_ATTRIBUTE_TLS void* this_op;

template <typename Data>
inline void execute(fcontext_transfer_t t) {
  auto const op = reinterpret_cast<operation<Data>*>(t.data);
  op->enter_op_finish_switch();
  op->main_ctx_ = t.fctx;
  op->start();
}

template <typename Data>
operation<Data>* current_op() {
  return reinterpret_cast<operation<Data>*>(this_op);
}

}  // namespace ctx
