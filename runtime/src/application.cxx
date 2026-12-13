// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include "application.h"
#include "delta_time_helper.h"
#include "frame_pacer.h"
#include "mem.h"

#include <aether/embed/no_name_37_Regular_otf.h>

#include <glad/glad.h>

namespace aether {

application::application() {
  _init();
}

application::~application() {
  _shutdown();
}

void application::run() {
  frame_pacer       fp(240);
  delta_time_helper dt;

  while (_is_running) {
    dt.sample();

    _poll_events();

    if (_is_minimized) {
      fp.nap();
      continue;
    }

    _update(dt.get());
    _draw();
  }
}

void application::_init() {
  SDL_Init(SDL_INIT_VIDEO);

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

  _sdl_window = SDL_CreateWindow("Aether Engine for Friday Night Funkin'", 1280, 720, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
  SDL_SetWindowMinimumSize(_sdl_window, 800, 600);

  _sdl_gl_ctx = SDL_GL_CreateContext(_sdl_window);
  gladLoadGLLoader((GLADloadproc) SDL_GL_GetProcAddress);
  SDL_GL_MakeCurrent(_sdl_window, _sdl_gl_ctx);

  // turn on vsync
  SDL_GL_SetSwapInterval(1);

  _is_running   = true;
  _is_minimized = false;
}

void application::_shutdown() {
  SDL_GL_DestroyContext(_sdl_gl_ctx);
  SDL_DestroyWindow(_sdl_window);
  SDL_Quit();
}

void application::_poll_events() {
  SDL_Event e;

  while (SDL_PollEvent(&e)) {
    switch (e.type) {
    case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
      if (e.window.windowID == SDL_GetWindowID(_sdl_window)) _is_running = false;
      break;
    case SDL_EVENT_QUIT:             _is_running = false; break;
    case SDL_EVENT_WINDOW_MINIMIZED: _is_minimized = true; break;
    case SDL_EVENT_WINDOW_RESTORED:  _is_minimized = false; break;
    }
  }
}

void application::_update(float dt) {
  _fd.update(dt);
}

void application::_draw() {
  glClear(GL_COLOR_BUFFER_BIT);

  SDL_GL_MakeCurrent(_sdl_window, _sdl_gl_ctx);
  SDL_GL_SwapWindow(_sdl_window);

  _fd.increment();
}

} // namespace aether