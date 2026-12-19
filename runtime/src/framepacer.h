/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include <cstdint>

namespace aeth {

class framepacer final {
 public:
  explicit framepacer(uint32_t targetfps);

  void settargetfps(uint32_t val);
  void sync();
  void nap();

 private:
  uint64_t _nextns;
  uint64_t _ns;

  uint32_t _targetfps;
};

} /* namespace aether */