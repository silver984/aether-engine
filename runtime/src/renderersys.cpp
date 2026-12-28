/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "renderersys.hpp"
#include "assert.hpp"

namespace aether {

void renderersys::_glcb(u32 src, u32 type, u32 id, u32 sev, i32 len, char const* msg, void const* ud) {
  AETHER_ASSERTNULL(ud);
  logsys* l = (logsys*) ud;
  l->trace("OpenGL (src: {}, type: {}, id: {}, sev: {}): {}", src, type, id, sev, msg);
}

void renderersys::_init(logsys* log, SDL_Window* window) {
  AETHER_ASSERTNULL(log);
  AETHER_ASSERTNULL(window);
  _log   = log;
  _glctx = SDL_GL_CreateContext(window);
  gladLoadGLLoader((GLADloadproc) SDL_GL_GetProcAddress);
  _enabledbg();
  SDL_GL_MakeCurrent(window, _glctx);
  /* turn on vsync */
  SDL_GL_SetSwapInterval(1);
  _imgbatcher._init();
}

void renderersys::_shutdown() {
  _imgbatcher._shutdown();
  SDL_GL_DestroyContext(_glctx);
}

void renderersys::_enabledbg() {
  i32 o{};
  glGetIntegerv(GL_CONTEXT_FLAGS, &o);
  if (o & GL_CONTEXT_FLAG_DEBUG_BIT) {
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(_glcb, _log);
  }
}

void renderersys::_begin() {
  glClear(GL_COLOR_BUFFER_BIT);
}

void renderersys::_end(SDL_Window* window) {
  AETHER_ASSERTNULL(window);
  SDL_GL_MakeCurrent(window, _glctx);
  SDL_GL_SwapWindow(window);
}

}