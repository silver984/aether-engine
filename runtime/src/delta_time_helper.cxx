// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include "delta_time_helper.h"

#include <SDL3/SDL.h>

namespace aether {

delta_time_helper::delta_time_helper() {
  _last_ns = SDL_GetTicksNS();
}

void delta_time_helper::sample() {
  std::uint64_t const now_ns = SDL_GetTicksNS();
  _val                       = (now_ns - _last_ns) / (float) SDL_NS_PER_SECOND;
  _last_ns                   = now_ns;
}

} // namespace aether