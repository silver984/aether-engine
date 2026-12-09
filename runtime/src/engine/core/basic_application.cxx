// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/core/basic_application.h>
#include <aether/engine/core/gl_manager.h>
#include <aether/engine/core/window_manager.h>
#include <aether/engine/gui.h>
#include <aether/macros.h>

#include <chrono>

namespace aether {

class delta_calculator final {
 public:
  delta_calculator() { last_ = std::chrono::steady_clock::now(); }

  void sample() {
    auto const                         now = std::chrono::steady_clock::now();
    std::chrono::duration<float> const diff(now - last_);
    val_  = diff.count();
    last_ = now;
  }

  float get() { return val_; }

 private:
  std::chrono::time_point<std::chrono::steady_clock> last_;
  float                                              val_{};
};

basic_application::~basic_application() {
  gui_manager::shutdown();
  gl_manager::shutdown();
  window_manager::shutdown();
}

/// @public
void basic_application::run() {
  delta_calculator dt;

  window_manager* window = window_manager::get();
  gl_manager*     gl     = gl_manager::get();
  gui_manager*    imgui  = gui_manager::get();

  while (window->is_running()) {
    dt.sample();
    float const dt_val = dt.get();

    window->poll_events();
    bool const window_minimized = window->is_minimized();

    if (window_minimized) {
      imgui->update(dt_val);
      imgui->draw(window_minimized);
      gl->make_current_ctx();

      if (imgui->viewport_count() == 1) {
        window->nap();
      }

      continue;
    }

    imgui->update(dt_val);
    update(dt_val);

    gl->clear();
    draw();
    imgui->draw(window_minimized);
    gl->make_current_ctx();
    window->swap_buffers();
  }
}

/// @protected
/// @note virtual
void basic_application::init() {
  window_manager::init(window_title(), window_size(), window_fps());
  window_manager::get()->set_minimum_size(minimum_window_size());
  gl_manager::init();
  gui_manager::init();
}

} // namespace aether