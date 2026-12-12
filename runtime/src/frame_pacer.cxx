// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include "frame_pacer.h"

#include <SDL3/SDL.h>

namespace aether {

frame_pacer::frame_pacer(std::uint32_t target_fps) {
  _next_ns = SDL_GetTicksNS();
  set_target_fps(target_fps);
}

void frame_pacer::set_target_fps(std::uint32_t val) {
  _target_fps = val;
  _ns         = SDL_NS_PER_SECOND / _target_fps;
}

void frame_pacer::sync() {
  _next_ns += _ns;
  std::uint64_t const now_ns = SDL_GetTicksNS();

  if (now_ns < _next_ns) {
    SDL_DelayPrecise(_next_ns - now_ns);
    return;
  }

  _next_ns = now_ns;
}

void frame_pacer::nap() {
  SDL_DelayNS(SDL_NS_PER_SECOND);
  _next_ns = SDL_GetTicksNS();
}

} // namespace aether