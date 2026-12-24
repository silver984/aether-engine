/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "gl/renderer.h"
#include "logsys.h"
#include "window.h"

#include <SDL3/SDL.h>

namespace aeth {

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

  logsys     _logger;
  window     _window;
  glrenderer _renderer;

  bool _isrunning = false;
  bool _ismini    = false;
};

} /* namespace aether */