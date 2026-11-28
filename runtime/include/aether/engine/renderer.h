// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_ENGINE_RENDERER_H_
#define AETHER_ENGINE_RENDERER_H_

#include "../ref.h"

#include <SDL3/SDL.h>

namespace aether {

class renderer final {
 private:
  renderer() = default;

 public:
  ~renderer();

  static unique_ref<renderer> create(SDL_Window& sdl_window);
  static bool                 ensure_gl_attributes();

  void clear();

  SDL_GLContext gl_ctx() const { return gl_ctx_; }

 private:
  SDL_GLContext gl_ctx_ = nullptr;
};

} // namespace aether

#endif // AETHER_ENGINE_RENDERER_H_