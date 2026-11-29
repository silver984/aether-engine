// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include "aether/ref/unique.h"
#include <aether/engine/application.h>

#include <aether/macros.h>

namespace aether {

frame_limiter::frame_limiter(std::uint64_t target_fps) {
  next_frame_ns_ = SDL_GetTicksNS();
  set(target_fps);
}

void frame_limiter::set(std::uint64_t val) {
  target_fps_ = val;
  frame_ns_   = 1'000'000'000 / target_fps_; // 1S / FPS
}

void frame_limiter::sync() {
  next_frame_ns_ += frame_ns_;
  std::uint64_t now_ns = SDL_GetTicksNS();
  if (now_ns < next_frame_ns_) {
    SDL_DelayPrecise(next_frame_ns_ - now_ns);
    return;
  }
  // fell behind, dont burst to catch up
  next_frame_ns_ = now_ns;
}

void frame_limiter::delay() {
  constexpr std::uint64_t DELAY_NS = 100'000'000; // 100MS
  SDL_DelayNS(DELAY_NS);
  next_frame_ns_ = SDL_GetTicksNS();              // dont burst on restore
}

application::~application() {
  renderer_.release();
  window_.release();
}

void application::run() {
  frame_limiter* ptr = new frame_limiter(target_fps());
  AE_ASSERT_NULLPTR(ptr);

  frame_limiter_ = unique_ref<frame_limiter>(ptr);
  AE_ASSERT_NULLPTR(frame_limiter_);

  while (window_->is_running()) {
    window_->poll_events();

    if (window_->is_minimized()) {
      frame_limiter_->delay();
      continue;
    }

    update();
    renderer_->clear();
    draw();

    window_->swap_buffers();
    frame_limiter_->sync();
  }

  frame_limiter_.release();
}

bool application::init() {
  window_ = window::create(window_title(), window_size());

  if (!window_) {
    return false;
  }

  window_->set_minimum_size(minimum_window_size());
  renderer_ = renderer::create(*window_->sdl());

  if (!renderer_) {
    return false;
  }

  return true;
}

} // namespace aether