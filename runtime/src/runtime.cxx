// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/window_manager.h>
#include <aether/macros.h>
#include <aether/runtime.h>

#include <imgui.h>

#include <format>

namespace aether {

/// @note static
/// @public
void runtime::launch() {
  runtime rt = basic_application::create<runtime>();
  rt.run();
}

/// @protected
void runtime::init() {
  basic_application::init();

  unique_ref<gui_window> debug_gui_ref = gui_window::create("##debug");
  AE_ASSERT_NULLPTR(debug_gui_ref);

  debug_gui_ = debug_gui_ref.get();
  debug_gui_->set_position(vec2<>(5.f, 5.f));
  debug_gui_->set_flags(ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove |
                        ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMouseInputs |
                        ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar);

  debug_gui_text_ = debug_gui_->add_element<gui_text>();
  AE_ASSERT_NULLPTR(debug_gui_text_);

  unique_ref<gui_window> menu = gui_window::create("Example Menu");
  AE_ASSERT_NULLPTR(menu);

  menu->add_element<gui_text>("An object based ImGui wrapper");
  menu->add_element<gui_separator>();
  menu->add_element<gui_checkbox>("Enabled", true);
  menu->add_element<gui_slider_float>("Amount", 0.5f, 0.f, 1.f);
  menu->add_element<gui_button>("Apply");

  unique_ref<gui_window> child = gui_window::create("Child Menu");
  AE_ASSERT_NULLPTR(child);

  child->set_size(vec2<>(300.f, 150.f));
  child->add_element<gui_text>("Owned as a child of the example menu");
  child->set_flags_as_child(ImGuiChildFlags_Borders);

  menu->push_child(std::move(child));

  gui_manager::get()->push_window(std::move(debug_gui_ref));
  gui_manager::get()->push_window(std::move(menu));

  frame_limiter* fl = window_manager::get()->get_frame_limiter();
  fl->set(240);

  window_manager::get()->set_vsync(true);
}

/// @protected
void runtime::update(float dt) {
  debug_gui_text_->set(std::format("FPS: {} ({:.4f}MS)\nMEM: {:.4f}MiB", running_fps_, dt,
                                   mem::current_bytes() / 1024.f / 1024.f));
  elapsed_since_second_ += dt;
  while (elapsed_since_second_ >= 1.f) {
    running_fps_         = frames_since_second_;
    frames_since_second_ = 0;
    elapsed_since_second_ -= 1.f;
  }
}

/// @protected
void runtime::draw() {
  ++frames_since_second_;
}

} // namespace aether
