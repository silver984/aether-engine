/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "renderer.h"
#include "../assert.h"

namespace aeth {

void glrenderer::_onlog(u32 src, u32 type, u32 id, u32 severity, int len, char const* msg, void const* data) {
  AETH_ASSERTNULL(data);
  glrenderer* o = (glrenderer*) data;
  o->_logger->trace("OpenGL msg (src: {}, type: {}, id: {}, severity: {}): {}", src, type, id, severity, msg);
}

void glrenderer::_init(logsys* logger, SDL_Window* window) {
  AETH_ASSERTNULL(logger);
  AETH_ASSERTNULL(window);
  _logger = logger;
  _glctx  = SDL_GL_CreateContext(window);
  gladLoadGLLoader((GLADloadproc) SDL_GL_GetProcAddress);
  _setdbg();
  SDL_GL_MakeCurrent(window, _glctx);
  /* turn on vsync */
  SDL_GL_SetSwapInterval(1);
}

void glrenderer::_shutdown() {
  SDL_GL_DestroyContext(_glctx);
}

void glrenderer::_setdbg() {
  int o;
  glGetIntegerv(GL_CONTEXT_FLAGS, &o);
  if (!(o & GL_CONTEXT_FLAG_DEBUG_BIT))
    return;
  glEnable(GL_DEBUG_OUTPUT);
  glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
  glDebugMessageCallback(_onlog, this);
}

void glrenderer::_begin() {
  glClear(GL_COLOR_BUFFER_BIT);
}

void glrenderer::_end(SDL_Window* window) {
  AETH_ASSERTNULL(window);
  SDL_GL_MakeCurrent(window, _glctx);
  SDL_GL_SwapWindow(window);
}

} /* namespace aeth */