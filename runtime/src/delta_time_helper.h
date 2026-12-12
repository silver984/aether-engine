// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include <cstdint>

namespace aether {

class delta_time_helper final {
 public:
  delta_time_helper();

  void  sample();
  float get() const { return _val; }

 private:
  uint64_t _last_ns;
  float    _val;
};

} // namespace aether