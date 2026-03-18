// Compiler for PHP (aka KPHP)
// Copyright (c) 2024 LLC «V Kontakte»
// Distributed under the GPL v3 License, see LICENSE.notice.txt

#pragma once

#include <cstdint>

#include "runtime-common/core/runtime-core.h"
#include "runtime-light/coroutine/task.h"
#include "runtime-light/k2-platform/k2-api.h"
#include "runtime-light/state/instance-state.h"
#include "runtime-light/stdlib/output/output-state.h"

namespace kphp::system {

inline auto exit(int32_t exit_code) noexcept -> kphp::coro::task<> {
  co_await InstanceState::get().run_instance_epilogue();
  k2::exit(exit_code);
}

} // namespace kphp::system

inline kphp::coro::task<> f$exit(mixed v = 0) noexcept { // TODO: make it synchronous
  int64_t exit_code{};
  if (v.is_string()) {
    OutputInstanceState::get().output_buffers.current_buffer().get() << v;
  } else if (v.is_int()) {
    int64_t v_code{v.to_int()};
    exit_code = v_code >= 0 && v_code <= 254 ? v_code : 1; // valid PHP exit codes: [0..254]
  } else {
    exit_code = 1;
  }
  co_await kphp::system::exit(static_cast<int32_t>(exit_code));
}

inline kphp::coro::task<> f$die(mixed v = 0) noexcept {
  co_await f$exit(std::move(v));
}
