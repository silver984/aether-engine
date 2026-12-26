/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_VISBILITYCOMP_HPP__
#define __AETHER_VISBILITYCOMP_HPP__

#include "nodecomp.hpp"

namespace aether {

class visibilitycomp : public nodecomp {
 public:
  using nodecomp::nodecomp;

  void toggle() {
    _val = !_val;
  }

  void set(bool o) {
    _val = o;
  }

  bool val() const {
    return _val;
  }

 private:
  bool _val = true;
};

}

#endif