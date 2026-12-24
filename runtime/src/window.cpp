/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "window.h"
#include "math/vec.h"

namespace aeth {

void window::_init() {
  constexpr vec2i size(1280, 720);
  constexpr float sizequot = (float) size[0] / size[1];
  _hnd                     = SDL_CreateWindow("Aether Engine", size[0], size[1], SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
  SDL_SetWindowMinimumSize(_hnd, size[0] / 2, size[1] / 2);
  SDL_SetWindowAspectRatio(_hnd, sizequot, sizequot);
}

void window::_shutdown() {
  SDL_DestroyWindow(_hnd);
}

} /* namespace aeth */