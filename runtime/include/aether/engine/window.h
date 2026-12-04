// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_ENGINE_WINDOW_H_
#define AETHER_ENGINE_WINDOW_H_

#include <aether/math/vec2.h>
#include <aether/ref.h>

#include <SDL3/SDL.h>

#include <cstdint>
#include <string_view>

namespace aether {

class window final {
 public:
  ~window();

  static unique_ref<window> create(std::string_view title, vec2<std::uint32_t> size);

  void set_minimum_size(vec2<std::uint32_t> val) const;
  bool set_vsync(bool val) const;

  SDL_Window* sdl() const { return sdl_; }
  bool        is_running() const { return is_running_; }
  bool        is_minimized() const { return is_minimized_; }
  bool        has_vsync() const;

  void poll_events();
  void swap_buffers() const;

 private:
  SDL_Window* sdl_          = nullptr;
  bool        is_running_   = false;
  bool        is_minimized_ = false;
};

} // namespace aether

#endif // AETHER_ENGINE_WINDOW_H_