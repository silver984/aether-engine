/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_WINDOW_HPP__
#define __AETHER_WINDOW_HPP__

#include <SDL3/SDL.h>

namespace aether {

class windowsys final {
 public:
  windowsys() = default;

 private:
  void _init();
  void _shutdown();

  SDL_Window* _hnd = nullptr;

  friend class app;
};

}

#endif