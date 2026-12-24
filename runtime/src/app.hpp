/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_APP_H__
#define __AETHER_APP_H__

#include "logsys.hpp"
#include "renderer.hpp"
#include "window.hpp"

#include <SDL3/SDL.h>

namespace aether {

class app final {
 public:
  app();
  ~app();

  void run();

 private:
  void _init();
  void _shutdown();

  void _pollevents();
  void _update(float dt);
  void _draw();

  logsys   _logger;
  window   _window;
  renderer _renderer;

  bool _isrunning = false;
  bool _ismini    = false;
};

}

#endif