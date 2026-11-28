// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/application.h>

#include <aether/macros.h>

namespace aether {

application::~application() {
  renderer_.release();
  window_.release();
}

void application::run() {
  while (window_->is_running()) {
    window_->poll_events();
    update();
    renderer_->clear();
    draw();
    window_->swap_buffers();
  }
}

bool application::init() {
  window_ = window::create(window_title(), window_size());

  if (!window_) {
    return false;
  }

  window_->set_minimum_size(minimum_window_size());
  renderer_ = renderer::create(*window_->get_sdl());

  if (!renderer_) {
    return false;
  }

  return true;
}

} // namespace aether