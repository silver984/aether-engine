// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include "application.h"
#include "delta_time_helper.h"
#include "frame_pacer.h"
#include "math/size2d.h"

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

  constexpr size2d<int> window_size(1280, 720);
  _sdl_window = SDL_CreateWindow("Aether Engine", window_size.width, window_size.height, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
  SDL_SetWindowMinimumSize(_sdl_window, window_size.width / 2, window_size.height / 2);

  constexpr vec2<> window_aspect_ratio(window_size.aspect_ratio());
  constexpr float  window_aspect = window_aspect_ratio.x / window_aspect_ratio.y;
  SDL_SetWindowAspectRatio(_sdl_window, window_aspect, window_aspect);

  _sdl_gl_ctx = SDL_GL_CreateContext(_sdl_window);
  gladLoadGLLoader(reinterpret_cast<GLADloadproc>(SDL_GL_GetProcAddress));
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
    case SDL_EVENT_QUIT:                      _is_running = false; break;
    case SDL_EVENT_WINDOW_MINIMIZED:          _is_minimized = true; break;
    case SDL_EVENT_WINDOW_RESTORED:           _is_minimized = false; break;
    case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED: _on_pixel_size_change(e); break;
    }
  }
}

void application::_update(float dt) {
}

void application::_draw() {
  glClear(GL_COLOR_BUFFER_BIT);

  SDL_GL_MakeCurrent(_sdl_window, _sdl_gl_ctx);
  SDL_GL_SwapWindow(_sdl_window);
}

void application::_on_pixel_size_change(SDL_Event const& e) {
  size2d<int> const window_size(e.window.data1, e.window.data2);
  vec2<> const      window_aspect_ratio(window_size.aspect_ratio());
  float const       aspect = window_aspect_ratio.x / window_aspect_ratio.y;

  size2d<int> vp_size(window_size);
  vp_size.height = static_cast<int>(window_size.width / aspect);

  if (vp_size.height > window_size.height) {
    vp_size.width  = static_cast<int>(window_size.height / aspect);
    vp_size.height = window_size.height;
  }

  glViewport((window_size.width - vp_size.width) / 2, (window_size.height - vp_size.height) / 2, vp_size.width, vp_size.height);
}

} // namespace aether