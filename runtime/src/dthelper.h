/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include <cstdint>

namespace aeth {

class dthelper final {
 public:
  dthelper();

  void  sample();
  float get() const {
    return _val;
  }

 private:
  uint64_t _lastns;
  float    _val;
};

} /* namespace aether */