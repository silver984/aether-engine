// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/renderer.h>
#include <aether/engine/window.h>

#include <aether/macros.h>
#include <aether/runtime.h>

namespace aether {

void runtime_launch() {
  unique_ref<window>   wndw = window::create();
  unique_ref<renderer> rndr = renderer::create(*wndw->get_sdl());

  AE_ASSERT(wndw != nullptr);
  AE_ASSERT(rndr != nullptr);

  while (wndw->is_running()) {
    wndw->poll_events();
    rndr->clear();
    wndw->swap_buffers();
  }
}

} // namespace aether