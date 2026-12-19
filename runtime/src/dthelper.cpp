/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "dthelper.h"

#include <SDL3/SDL.h>

namespace aeth {

dthelper::dthelper() {
  _lastns = SDL_GetTicksNS();
}

void dthelper::sample() {
  uint64_t const now = SDL_GetTicksNS();
  _val               = (now - _lastns) / 1'000'000'000.f;
  _lastns            = now;
}

} /* namespace aether */