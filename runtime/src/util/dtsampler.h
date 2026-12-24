/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "../int.h"

namespace aeth {

class dtsampler final {
 public:
  dtsampler();

  void sample();

  float get() const {
    return _val;
  }

 private:
  u64 _lastns;

  float _val;
};

} /* namespace aether */