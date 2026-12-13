// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include <cstdint>

namespace aether {

class frame_diagnostic final {
 public:
  void update(float dt);
  void increment() { ++_running_fps; }

  uint32_t evaluated_fps() const { return _eval_fps; }

 private:
  uint32_t _eval_fps    = 0;
  uint32_t _running_fps = 0;

  float _since_second = 0.f;
};

} // namespace aether