// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_ENGINE_WINDOW_H_
#define AETHER_ENGINE_WINDOW_H_

#include "../ref.h"

#include <SDL3/SDL.h>

namespace aether {

class window final {
 public:
  ~window();

  [[nodiscard]] static unique_ref<window> create();

  [[nodiscard]] bool        is_running() const { return is_running_; }
  [[nodiscard]] SDL_Window* get_sdl() const { return sdl_window_; }

  void poll_events();
  void swap_buffers() const;

 private:
  SDL_Window* sdl_window_ = nullptr;
  bool        is_running_ = false;
};

} // namespace aether

#endif // AETHER_ENGINE_WINDOW_H_