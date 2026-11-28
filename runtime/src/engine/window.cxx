// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/renderer.h>
#include <aether/engine/window.h>

namespace aether {

window::~window() {
  SDL_DestroyWindow(sdl_window_);
  SDL_Quit();
}

unique_ref<window> window::create(std::string_view title, vec2<std::uint32_t> size) {
  if (!SDL_Init(SDL_INIT_VIDEO) || !renderer::ensure_gl_attributes()) {
    return nullptr;
  }

  unique_ref<window> out(new window);
  out->sdl_window_ =
    SDL_CreateWindow(title.data(), size.x, size.y, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);

  if (!out->sdl_window_) {
    return nullptr;
  }

  out->is_running_ = true;
  return out;
}

void window::set_minimum_size(vec2<std::uint32_t> val) const {
  SDL_SetWindowMinimumSize(sdl_window_, val.x, val.y);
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