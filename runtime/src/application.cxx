// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include "application.h"
#include "assert.h"
#include "delta_time_helper.h"
#include "frame_pacer.h"
#include "gl/shader.h"
#include "math/vec2.h"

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

  constexpr vec2<int> window_size(1280, 720);
  constexpr float     window_size_quot = window_size.quotient();

  _sdl_window = SDL_CreateWindow("Aether Engine", window_size.x, window_size.y, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
  SDL_SetWindowMinimumSize(_sdl_window, window_size.x / 2, window_size.y / 2);
  SDL_SetWindowAspectRatio(_sdl_window, window_size_quot, window_size_quot);

  _sdl_gl_ctx = SDL_GL_CreateContext(_sdl_window);
  gladLoadGLLoader(reinterpret_cast<GLADloadproc>(SDL_GL_GetProcAddress));
  SDL_GL_MakeCurrent(_sdl_window, _sdl_gl_ctx);

  // turn on vsync
  SDL_GL_SetSwapInterval(1);

  gl_shader vertex_shader = gl_shader::create(GL_VERTEX_SHADER);
  vertex_shader.set_source(gl_vertex_shader_src);

  gl_shader fragment_shader = gl_shader::create(GL_FRAGMENT_SHADER);
  fragment_shader.set_source(gl_fragment_shader_src);

  AETH_ASSERT(vertex_shader.compile());
  AETH_ASSERT(fragment_shader.compile());

  _gl_program = gl_program::create();
  _gl_program.attach_shader(vertex_shader);
  _gl_program.attach_shader(fragment_shader);

  vertex_shader.release();
  fragment_shader.release();

  AETH_ASSERT(_gl_program.link());

  _is_running   = true;
  _is_minimized = false;
}

void application::_shutdown() {
  _gl_program.release();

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

  { gl_program_guard const gl_prog_guard(_gl_program); }

  SDL_GL_MakeCurrent(_sdl_window, _sdl_gl_ctx);
  SDL_GL_SwapWindow(_sdl_window);
}

void application::_on_pixel_size_change(SDL_Event const& e) {
  vec2<int> const window_size(e.window.data1, e.window.data2);
  float const     quot = window_size.quotient();

  vec2<int> vp_size(window_size);
  vp_size.y = static_cast<int>(window_size.x / quot);

  if (vp_size.y > window_size.y) {
    vp_size.x = static_cast<int>(window_size.y / quot);
    vp_size.y = window_size.y;
  }

  glViewport((window_size.x - vp_size.x) / 2, (window_size.y - vp_size.y) / 2, vp_size.x, vp_size.y);
}

} // namespace aether