/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "renderer.hpp"
#include "assert.hpp"

namespace aether {

void renderer::_gllog(u32 src, u32 type, u32 id, u32 severity, int len, char const* msg, void const* data) {
  aether_assertnull(data);
  renderer* o = (renderer*) data;
  o->_logger->trace("OpenGL msg (src: {}, type: {}, id: {}, severity: {}): {}", src, type, id, severity, msg);
}

void renderer::_init(logsys* logger, SDL_Window* window) {
  aether_assertnull(logger);
  aether_assertnull(window);
  _logger = logger;
  _glctx  = SDL_GL_CreateContext(window);
  gladLoadGLLoader((GLADloadproc) SDL_GL_GetProcAddress);
  _setdbg();
  SDL_GL_MakeCurrent(window, _glctx);
  /* turn on vsync */
  SDL_GL_SetSwapInterval(1);
}

void renderer::_shutdown() {
  SDL_GL_DestroyContext(_glctx);
}

void renderer::_setdbg() {
  int o;
  glGetIntegerv(GL_CONTEXT_FLAGS, &o);
  if (!(o & GL_CONTEXT_FLAG_DEBUG_BIT))
    return;
  glEnable(GL_DEBUG_OUTPUT);
  glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
  glDebugMessageCallback(_gllog, this);
}

void renderer::_begin() {
  glClear(GL_COLOR_BUFFER_BIT);
}

void renderer::_end(SDL_Window* window) {
  aether_assertnull(window);
  SDL_GL_MakeCurrent(window, _glctx);
  SDL_GL_SwapWindow(window);
}

}