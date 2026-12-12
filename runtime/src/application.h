// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include "frame_pacer.h"

#include <SDL3/SDL.h>

namespace aether {

class application final {
 public:
  application();
  ~application();

  void run();

 private:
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