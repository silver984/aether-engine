/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_DTSAMPLER_HPP__
#define __AETHER_DTSAMPLER_HPP__

#include "primtypes.hpp"

namespace aether {

class delta final {
 public:
  delta();

  void sample();

  f32 get() const {
    return _val;
  }

 private:
  u64 _lastns;
  f32 _val;
};

}

#endif