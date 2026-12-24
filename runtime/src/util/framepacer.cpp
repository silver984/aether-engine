/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "framepacer.h"

#include <SDL3/SDL.h>

namespace aeth {

framepacer::framepacer(u32 tarfps) {
  _nextns = SDL_GetTicksNS();
  settargetfps(tarfps);
}

void framepacer::settargetfps(u32 v) {
  _tarfps = v;
  _ns     = 1'000'000'000 / _tarfps;
}

void framepacer::sync() {
  _nextns += _ns;
  u64 const nsnow = SDL_GetTicksNS();
  if (nsnow < _nextns) {
    SDL_DelayPrecise(_nextns - nsnow);
    return;
  }
  _nextns = nsnow;
}

void framepacer::nap() {
  SDL_DelayNS(100'000'000);
  _nextns = SDL_GetTicksNS();
}

} /* namespace aether */