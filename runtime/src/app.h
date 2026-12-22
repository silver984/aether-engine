/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "gl/prog.h"
#include "gl/tex.h"
#include "gl/uni.h"
#include "gl/vtx.h"
#include "logsys.h"
#include "math/mat3.h"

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

  SDL_Window* _sdlwindow = nullptr;

  /* todo: move gl stuff away */
  SDL_GLContext _sdlglctx = nullptr;

  logsys _logger;

  glprog   _prog;
  glvtxarr _vao;
  gluni    _uproj;
  gluni    _usampler;
  gltex    _whitetex;

  mat3 _proj = mat3::iden();

  bool _isrunning = false;
  bool _ismini    = false;
};

} /* namespace aether */