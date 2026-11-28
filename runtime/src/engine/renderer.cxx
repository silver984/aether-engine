// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/renderer.h>
#include <aether/macros.h>

#include <glad/glad.h>

namespace aether {

renderer::~renderer() {
  SDL_GL_DestroyContext(sdl_gl_ctx_);
}

unique_ref<renderer> renderer::create(SDL_Window* sdl_window) {
  AE_ASSERT(sdl_window != nullptr);

  unique_ref<renderer> out = create_unique_ref<renderer>();
  out->sdl_gl_ctx_         = SDL_GL_CreateContext(sdl_window);

  if (!out->sdl_gl_ctx_ ||
      !gladLoadGLLoader(reinterpret_cast<GLADloadproc>(SDL_GL_GetProcAddress))) {
    return nullptr;
  }

  return out;
}

bool renderer::ensure_gl_attributes() {
  return SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3) &&
         SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3) &&
         SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
}

void renderer::clear() {
  glClear(GL_COLOR_BUFFER_BIT);
}

} // namespace aether