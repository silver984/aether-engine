/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_SCENESYS_HPP__
#define __AETHER_SCENESYS_HPP__

#include "context.hpp"

namespace aether {

class scenesys final {
 public:
  scenesys() {}

 private:
  void _init();
  void _shutdown();

  context const* _ctx = nullptr;

  friend class app;
};

}

#endif