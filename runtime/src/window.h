/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include <SDL3/SDL.h>

namespace aeth {

class window final {
 public:
  window() = default;

 private:
  void _init();
  void _shutdown();

  SDL_Window* _hnd = nullptr;

  friend class app;
};

} /* namespace aeth */