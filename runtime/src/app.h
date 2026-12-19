/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "gl/prog.h"

#include <SDL3/SDL.h>

namespace aeth {

class app final {
 public:
  app();
  app(app const&)            = delete;
  app& operator=(app const&) = delete;

  ~app();

  void run();

 private:
  void _init();
  void _initsdl();

  void _createsdlwindow();
  void _createsdlglctx();

  void _shutdown();

  void _pollevents();
  void _update(float dt);
  void _draw();

  void _onpixelsizechange(SDL_Event const& e);

  SDL_Window*   _sdlwindow;
  SDL_GLContext _sdlglctx;

  glprog _glprog;

  bool _isrunning;
  bool _ismini;
};

} /* namespace aether */