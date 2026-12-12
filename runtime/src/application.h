// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include "frame_pacer.h"

#include <SDL3/SDL.h>

#include <cstdint>

namespace aether {

class application final {
 public:
  application();
  ~application();

  void run();

 private:
  static SDL_HitTestResult _hit_test_callback(SDL_Window* window, SDL_Point const* area, void*);

  static constexpr uint32_t _font_size_px     = 13;
  static constexpr uint32_t _titlebar_size_px = 24;
  static constexpr uint32_t _border_size_px   = 8;

  void _init();
  void _shutdown();

  void _poll_events();
  void _update(float dt);
  void _draw(frame_pacer& fp);

  SDL_Window*   _sdl_window;
  SDL_GLContext _sdl_gl_ctx;

  bool _is_running;
  bool _is_minimized;
};

} // namespace aether