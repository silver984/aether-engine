/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_APP_H__
#define __AETHER_APP_H__

#include "context.hpp"
#include "logsys.hpp"
#include "rendersys.hpp"
#include "scenesys.hpp"
#include "windowsys.hpp"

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

  logsys    _logger;
  windowsys _window;
  rendersys _renderer;
  scenesys  _scene;

  context _ctx;

  bool _isrunning = false;
  bool _ismini    = false;
};

}

#endif