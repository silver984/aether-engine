/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "app.h"
#include "assert.h"
#include "dthelper.h"
#include "framepacer.h"
#include "gl/shader.h"
#include "math/vec2.h"

#include <glad/glad.h>

namespace aeth {

app::app() {
  _init();
}

app::~app() {
  _shutdown();
}

void app::run() {
  framepacer fp(240);
  dthelper   dt;
  while (_isrunning) {
    dt.sample();
    _pollevents();
    if (_ismini) {
      fp.nap();
      continue;
    }
    _update(dt.get());
    _draw();
  }
}

void app::_init() {
  _initsdl();
  _createsdlwindow();
  _createsdlglctx();
  /* turn on vsync. */
  SDL_GL_SetSwapInterval(1);
  /* todo: move this stuff somewhere else. */
  /* maybe `glenv` or something */
  {
    glshader vtxshader  = glshader::create(GL_VERTEX_SHADER);
    glshader fragshader = glshader::create(GL_FRAGMENT_SHADER);
    _glprog             = glprog::create();
    vtxshader.setsource(glvtxshadersrc);
    fragshader.setsource(glfragshadersrc);
    AETH_ASSERT(vtxshader.compile() == true);
    AETH_ASSERT(fragshader.compile() == true);
    _glprog.attachshader(vtxshader);
    _glprog.attachshader(fragshader);
  }
  AETH_ASSERT(_glprog.link());
  _glprog.equip();
  _isrunning = true;
  _ismini    = false;
}

void app::_shutdown() {
  _glprog.release();
  SDL_GL_DestroyContext(_sdlglctx);
  SDL_DestroyWindow(_sdlwindow);
  SDL_Quit();
}

void app::_initsdl() {
  SDL_Init(SDL_INIT_VIDEO);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
}

void app::_createsdlwindow() {
  constexpr vec2<int> size     = vec2<int>(1280, 720);
  constexpr float     sizequot = size.quotient();
  _sdlwindow                   = SDL_CreateWindow("Aether Engine", size.x, size.y, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
  SDL_SetWindowMinimumSize(_sdlwindow, size.x / 2, size.y / 2);
  SDL_SetWindowAspectRatio(_sdlwindow, sizequot, sizequot);
}

void app::_createsdlglctx() {
  _sdlglctx = SDL_GL_CreateContext(_sdlwindow);
  gladLoadGLLoader(reinterpret_cast<GLADloadproc>(SDL_GL_GetProcAddress));
  SDL_GL_MakeCurrent(_sdlwindow, _sdlglctx);
}

void app::_pollevents() {
  SDL_Event e;
  while (SDL_PollEvent(&e)) {
    switch (e.type) {
    case SDL_EVENT_QUIT:                      _isrunning = false; break;
    case SDL_EVENT_WINDOW_MINIMIZED:          _ismini = true; break;
    case SDL_EVENT_WINDOW_RESTORED:           _ismini = false; break;
    case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED: _onpixelsizechange(e); break;
    }
  }
}

void app::_update(float dt) {
}

void app::_draw() {
  glClear(GL_COLOR_BUFFER_BIT);
  SDL_GL_MakeCurrent(_sdlwindow, _sdlglctx);
  SDL_GL_SwapWindow(_sdlwindow);
}

void app::_onpixelsizechange(SDL_Event const& e) {
  vec2<int> const windowsize = vec2<int>(e.window.data1, e.window.data2);
  vec2<int>       vpsize     = windowsize;
  float const     quot       = windowsize.quotient();
  vpsize.y                   = (int) (windowsize.x / quot);
  if (vpsize.y > windowsize.y) {
    vpsize.x = (int) (windowsize.y / quot);
    vpsize.y = windowsize.y;
  }
  glViewport((windowsize.x - vpsize.x) / 2, (windowsize.y - vpsize.y) / 2, vpsize.x, vpsize.y);
}

} // namespace aeth