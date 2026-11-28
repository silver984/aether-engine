// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/renderer.h>
#include <aether/engine/window.h>

namespace aether {

window::~window() {
  SDL_DestroyWindow(sdl_window_);
  SDL_Quit();
}

unique_ref<window> window::create() {
  if (!SDL_Init(SDL_INIT_VIDEO) || !renderer::ensure_gl_attributes()) {
    return nullptr;
  }

  unique_ref<window> out = create_unique_ref<window>();
  out->sdl_window_ =
    SDL_CreateWindow("Aether Engine", 1280, 720, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);

  if (!out->sdl_window_) {
    return nullptr;
  }

  out->is_running_ = true;
  return out;
}

void window::poll_events() {
  SDL_Event event;
  while (SDL_PollEvent(&event)) {
    if (event.type == SDL_EVENT_QUIT) {
      is_running_ = false;
    }
  }
}

void window::swap_buffers() const {
  SDL_GL_SwapWindow(sdl_window_);
}

} // namespace aether