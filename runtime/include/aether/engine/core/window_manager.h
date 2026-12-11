// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_ENGINE_CORE_WINDOW_MANAGER_H__
#define __AETHER_ENGINE_CORE_WINDOW_MANAGER_H__

#include <aether/engine/math/vec2.h>
#include <aether/engine/ref.h>

#include <SDL3/SDL.h>

#include <cstdint>
#include <string_view>

namespace aether {

class frame_limiter final {
 public:
  explicit frame_limiter(std::uint32_t target_fps);

  void set(std::uint64_t val);
  void sync();
  void delay();

 private:
  std::uint64_t next_frame_ns_;
  std::uint64_t frame_ns_;

  std::uint32_t target_fps_;
};

class window_manager final {
  friend class basic_application;

 public:
  window_manager(std::uint64_t fps)
    : frame_limiter_(fps) {}

  ~window_manager();

 private:
  static void init(std::string_view title, vec2<std::uint32_t> size, std::uint32_t fps);
  static void shutdown();

 public:
  static window_manager* get();

  void set_minimum_size(vec2<std::uint32_t> val) const;
  bool set_vsync(bool val) const;

  SDL_Window*    sdl_handle() const { return sdl_handle_; }
  frame_limiter* get_frame_limiter() { return &frame_limiter_; }
  bool           is_running() const { return is_running_; }
  bool           is_minimized() const { return is_minimized_; }
  bool           has_vsync() const;

 private:
  void poll_events();
  void nap();
  void swap_buffers();

  SDL_Window* sdl_handle_ = nullptr;

  frame_limiter frame_limiter_;

  bool is_running_   = false;
  bool is_minimized_ = false;
};

} // namespace aether

#endif // __AETHER_ENGINE_CORE_WINDOW_MANAGER_H__