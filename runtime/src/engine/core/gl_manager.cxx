// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/core/gl_manager.h>
#include <aether/engine/core/window_manager.h>
#include <aether/engine/mem.h>
#include <aether/macros.h>

#include <glad/glad.h>

namespace {

aether::gl_manager* gl_manager_instance = nullptr;

}

namespace aether {

gl_manager::~gl_manager() {
  SDL_GL_DestroyContext(ctx_);
}

void gl_manager::init() {
  gl_manager_instance = mem::alloc<gl_manager>();
  AETH_ASSERT_NULL(gl_manager_instance);

  gl_manager_instance->ctx_ = SDL_GL_CreateContext(window_manager::get()->sdl_handle());
  AETH_ASSERT_NULL(gl_manager_instance->ctx_);

  AETH_ASSERT(gladLoadGLLoader(reinterpret_cast<GLADloadproc>(SDL_GL_GetProcAddress)));

  gl_manager_instance->make_current_ctx();
}

void gl_manager::shutdown() {
  mem::free(gl_manager_instance);
  gl_manager_instance = nullptr;
}

gl_manager* gl_manager::get() {
  AETH_ASSERT_NULL(gl_manager_instance);
  return gl_manager_instance;
}

void gl_manager::clear() {
  glClear(GL_COLOR_BUFFER_BIT);
}

void gl_manager::make_current_ctx() {
  SDL_GL_MakeCurrent(window_manager::get()->sdl_handle(), ctx_);
}

} // namespace aether