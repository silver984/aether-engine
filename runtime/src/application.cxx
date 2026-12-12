// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include "application.h"
#include "delta_time_helper.h"
#include "frame_pacer.h"

#include <SDL3/SDL.h>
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
    _draw(fp);
  }
}

SDL_HitTestResult application::_hit_test_callback(SDL_Window* window, SDL_Point const* area, void*) {
  int w, h;
  SDL_GetWindowSize(window, &w, &h);

  bool const left   = area->x < _border_size_px;
  bool const right  = area->x >= w - _border_size_px;
  bool const top    = area->y < _border_size_px;
  bool const bottom = area->y >= h - _border_size_px;

  if (top && left) return SDL_HITTEST_RESIZE_TOPLEFT;
  if (top && right) return SDL_HITTEST_RESIZE_TOPRIGHT;
  if (bottom && left) return SDL_HITTEST_RESIZE_BOTTOMLEFT;
  if (bottom && right) return SDL_HITTEST_RESIZE_BOTTOMRIGHT;
  if (left) return SDL_HITTEST_RESIZE_LEFT;
  if (right) return SDL_HITTEST_RESIZE_RIGHT;
  if (top) return SDL_HITTEST_RESIZE_TOP;
  if (bottom) return SDL_HITTEST_RESIZE_BOTTOM;

  constexpr uint32_t btns_width = 100;
  if (area->y < _titlebar_size_px && area->x < (w - btns_width)) return SDL_HITTEST_DRAGGABLE;
  return SDL_HITTEST_NORMAL;
}

void application::_init() {
  SDL_Init(SDL_INIT_VIDEO);

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

  _sdl_window = SDL_CreateWindow("Aether Engine for Friday Night Funkin'", 1280, 720 + _titlebar_size_px, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_BORDERLESS);
  SDL_SetWindowHitTest(_sdl_window, application::_hit_test_callback, nullptr);
  SDL_SetWindowMinimumSize(_sdl_window, 800, 600 + _titlebar_size_px);

  _sdl_gl_ctx = SDL_GL_CreateContext(_sdl_window);

  gladLoadGLLoader((GLADloadproc) SDL_GL_GetProcAddress);
  SDL_GL_MakeCurrent(_sdl_window, _sdl_gl_ctx);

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
    case SDL_EVENT_QUIT:
      _is_running = false;
      break;
    case SDL_EVENT_WINDOW_MINIMIZED:
      _is_minimized = true;
      break;
    case SDL_EVENT_WINDOW_RESTORED:
      _is_minimized = false;
      break;
    }
  }
}

void application::_update(float dt) {
}

void application::_draw(frame_pacer& fp) {
  glClear(GL_COLOR_BUFFER_BIT);

  SDL_GL_MakeCurrent(_sdl_window, _sdl_gl_ctx);
  SDL_GL_SwapWindow(_sdl_window);

  fp.sync();
}

} // namespace aether