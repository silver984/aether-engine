// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include <cstdint>

namespace aether {

class frame_pacer final {
 public:
  explicit frame_pacer(uint32_t target_fps);

  void set_target_fps(uint32_t val);
  void sync();
  void nap();

 private:
  uint64_t _next_ns;
  uint64_t _ns;

  uint32_t _target_fps;
};

} // namespace aether