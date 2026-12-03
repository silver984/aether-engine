// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_ENGINE_APPLICATION_H_
#define AETHER_ENGINE_APPLICATION_H_

#include "renderer.h"
#include "window.h"
#include <aether/imgui/imgui.h>

namespace aether {

class frame_limiter final {
 public:
  explicit frame_limiter(std::uint64_t target_fps);

  void set(std::uint64_t val);
  void sync();
  void delay();

 private:
  std::uint64_t next_frame_ns_;
  std::uint64_t frame_ns_;
  std::uint32_t target_fps_;
};

class application {
 public:
  virtual ~application();

  template <std::derived_from<application> T, typename... Args>
  static unique_ref<T> create(Args&&... args) {
    T* ptr = mem::alloc<T>(std::forward<Args>(args)...);

    if (!ptr) {
      return nullptr;
    }

    unique_ref<T> out(ptr);

    if (out && out->call_init()) {
      return out;
    }

    mem::free(ptr);
    return nullptr;
  }

  void run();

  window*        get_window() { return window_.get(); }
  renderer*      get_renderer() { return renderer_.get(); }
  imgui_manager* get_imgui_manager() { return imgui_manager_.get(); }

 protected:
  virtual bool init();
  virtual void update(float dt);
  virtual void draw();

  virtual constexpr std::string_view    window_title() const        = 0;
  virtual constexpr vec2<std::uint32_t> window_size() const         = 0;
  virtual constexpr vec2<std::uint32_t> minimum_window_size() const = 0;

  std::uint32_t target_fps() const { return target_fps_; }
  void          set_target_fps(std::uint32_t val) {
    target_fps_ = val;
    if (frame_limiter_) {
      frame_limiter_->set(val);
    }
  }

 private:
  bool call_init() { return init(); }

  unique_ref<window>        window_;
  unique_ref<renderer>      renderer_;
  unique_ref<frame_limiter> frame_limiter_;
  unique_ref<imgui_manager> imgui_manager_;

  std::uint32_t target_fps_ = 60;
};

} // namespace aether

#endif // AETHER_ENGINE_APPLICATION_H_
