/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "app.hpp"
#include "context.hpp"
#include "delta.hpp"
#include "framepacer.hpp"

#include <glad/glad.h>

namespace aether {

app::app() {
  _init();
}

app::~app() {
  _shutdown();
}

void app::run() {
  framepacer fp(240);
  delta      dt;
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
  _logger._init();
  /* this is so damn ugly */
  SDL_Init(SDL_INIT_VIDEO);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);
  _window._init();
  _renderer._init(&_logger, _window._hnd);
  _ctx = context(&_logger, &_window, &_renderer, &_scene);
  _scene._init(&_ctx);
  _isrunning = true;
}

void app::_shutdown() {
  /* LIFO shutdown */
  _scene._shutdown();
  _renderer._shutdown();
  _window._shutdown();
  SDL_Quit();
  _logger._shutdown();
}

void app::_pollevents() {
  SDL_Event e;
  while (SDL_PollEvent(&e)) {
    switch (e.type) {
    case SDL_EVENT_QUIT:             _isrunning = false; break;
    case SDL_EVENT_WINDOW_MINIMIZED: _ismini = true; break;
    case SDL_EVENT_WINDOW_RESTORED:  _ismini = false; break;
    }
  }
}

void app::_update(float dt) {
  _scene._update(dt);
}

void app::_draw() {
  _renderer._begin();
  _scene._draw();
  _renderer._end(_window._hnd);
}

}
