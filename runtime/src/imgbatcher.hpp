/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_IMGBATCHER_HPP__
#define __AETHER_IMGBATCHER_HPP__

#include "elembuf.hpp"

namespace aether {

class imgbatcher final {
 public:
  imgbatcher() {}

 private:
  void _init();
  void _shutdown();

  elembuf _ebo;

  friend class renderersys;
};

}

#endif