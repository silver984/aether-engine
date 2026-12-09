// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/core/window_manager.h>
#include <aether/funkin/runtime.h>
#include <aether/macros.h>

#include <imgui.h>

#include <format>

namespace aether {

/// @note static
/// @public
void funkin_runtime::launch() {
  funkin_runtime rt = basic_application::create<funkin_runtime>();
  rt.run();
}

/// @protected
void funkin_runtime::init() {
  basic_application::init();

  debug_gui_ = gui_window::create("##debug");
  AE_ASSERT_NULLPTR(debug_gui_);

  debug_gui_->set_position(vec2<>(5.f, 5.f));
  debug_gui_->set_flags(ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove |
                        ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMouseInputs |
                        ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar);

  debug_gui_text_ = gui_element::create<gui_text>();
  AE_ASSERT_NULLPTR(debug_gui_text_);

  debug_gui_->add_element(debug_gui_text_);

  gui_manager::get()->push_window(debug_gui_);
  window_manager::get()->get_frame_limiter()->set(240);
  window_manager::get()->set_vsync(true);
}

/// @protected
void funkin_runtime::update(float dt) {
  float const heap_usage       = mem::heap_size() / 1024.f / 1024.f;
  float const total_heap_usage = mem::total_heap_size() / 1024.f / 1024.f;

  std::string const deb_txt = std::format("FPS: {} ({:.4f}MS)\nMEM: {:.2f}MiB / {:.2f}MiB",
                                          running_fps_, dt, heap_usage, total_heap_usage);

  debug_gui_text_->set(deb_txt);
  elapsed_since_second_ += dt;

  while (elapsed_since_second_ >= 1.f) {
    running_fps_         = frames_since_second_;
    frames_since_second_ = 0;
    elapsed_since_second_ -= 1.f;
  }
}

/// @protected
void funkin_runtime::draw() {
  ++frames_since_second_;
}

} // namespace aether
