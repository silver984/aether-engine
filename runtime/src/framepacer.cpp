/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "framepacer.h"

#include <SDL3/SDL.h>

namespace aeth {

framepacer::framepacer(uint32_t targetfps) {
  _nextns = SDL_GetTicksNS();
  settargetfps(targetfps);
}

void framepacer::settargetfps(uint32_t val) {
  _targetfps = val;
  _ns        = 1'000'000'000 / _targetfps;
}

void framepacer::sync() {
  _nextns += _ns;
  uint64_t const nsnow = SDL_GetTicksNS();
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