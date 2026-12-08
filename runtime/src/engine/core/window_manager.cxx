// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/core/gl_manager.h>
#include <aether/engine/core/window_manager.h>
#include <aether/engine/gui.h>
#include <aether/macros.h>

#include <imgui_impl_sdl3.h>

namespace {

aether::window_manager* window_manager_instance = nullptr;

}

namespace aether {

/// @public
frame_limiter::frame_limiter(std::uint32_t target_fps) {
  next_frame_ns_ = SDL_GetTicksNS();
  set(target_fps);
}

/// @public
void frame_limiter::set(std::uint64_t val) {
  target_fps_ = val;
  frame_ns_   = 1'000'000'000 / (std::uint64_t) target_fps_; // 1S / FPS
}

/// @public
void frame_limiter::sync() {
  next_frame_ns_ += frame_ns_;
  std::uint64_t now_ns = SDL_GetTicksNS();
  if (now_ns < next_frame_ns_) {
    SDL_DelayPrecise(next_frame_ns_ - now_ns);
    return;
  }
  // fell behind, dont burst to catch up
  next_frame_ns_ = now_ns;
}

/// @public
void frame_limiter::delay() {
  constexpr std::uint64_t DELAY_NS = 100'000'000; // 100MS
  SDL_DelayNS(DELAY_NS);
  next_frame_ns_ = SDL_GetTicksNS();              // dont burst on restore
}

/// @public
window_manager::~window_manager() {
  SDL_DestroyWindow(sdl_handle_);
  SDL_Quit();
}

/// @private
/// @note static
void window_manager::init(std::string_view title, vec2<std::uint32_t> size, std::uint32_t fps) {
  {
    bool res = SDL_Init(SDL_INIT_VIDEO);
    AE_ASSERT(res == true);
  }

  {
    bool res = SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3) &&
               SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3) &&
               SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    AE_ASSERT(res == true);
  }

  window_manager_instance = mem::alloc<window_manager>(fps);
  AE_ASSERT_NULLPTR(window_manager_instance);

  window_manager_instance->sdl_handle_ = SDL_CreateWindow(title.data(), (int) size.x, (int) size.y,
                                                          SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
  AE_ASSERT_NULLPTR(window_manager_instance->sdl_handle_);

  window_manager_instance->is_running_ = true;
}

/// @private
/// @note static
void window_manager::shutdown() {
  mem::free(window_manager_instance);
  window_manager_instance = nullptr;
}

/// @note static
window_manager* window_manager::get() {
  AE_ASSERT_NULLPTR(window_manager_instance);
  return window_manager_instance;
}

/// @public
void window_manager::set_minimum_size(vec2<std::uint32_t> val) const {
  SDL_SetWindowMinimumSize(sdl_handle_, val.x, val.y);
}

/// @public
bool window_manager::set_vsync(bool val) const {
  return SDL_GL_SetSwapInterval(val) == 1;
}

/// @public
bool window_manager::has_vsync() const {
  int i{};
  if (SDL_GL_GetSwapInterval(&i)) {
    return i == 1;
  }
  return false;
}

/// @private
void window_manager::poll_events() {
  SDL_Event e;

  while (SDL_PollEvent(&e)) {
    gui_manager::get()->process_event(e);

    switch (e.type) {
    case SDL_EVENT_WINDOW_CLOSE_REQUESTED: {
      if (e.window.windowID == SDL_GetWindowID(sdl_handle_)) {
        is_running_ = false;
      }
      break;
    }
    case SDL_EVENT_QUIT: {
      is_running_ = false;
      break;
    }
    case SDL_EVENT_WINDOW_MINIMIZED: {
      is_minimized_ = true;
      break;
    }
    case SDL_EVENT_WINDOW_RESTORED: {
      is_minimized_ = false;
      break;
    }
    }
  }
}

/// @private
void window_manager::nap() {
  frame_limiter_.delay();
}

/// @private
void window_manager::swap_buffers() {
  SDL_GL_SwapWindow(sdl_handle_);
  frame_limiter_.sync();
}

} // namespace aether