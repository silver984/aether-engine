// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include "frame_diagnostic.h"

namespace aether {

void frame_diagnostic::update(float dt) {
  _since_second += dt;

  while (_since_second >= 1.f) {
    _eval_fps    = _running_fps;
    _running_fps = 0;
    _since_second -= 1.f;
  }
}

} // namespace aether