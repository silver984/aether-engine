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

  unique_ref<imgui_window> debug_imgui_ref = imgui_window::create("##debug");
  AE_ASSERT_NULLPTR(debug_imgui_ref);

  debug_imgui_ = debug_imgui_ref.get();
  debug_imgui_->set_flags(ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove |
                          ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMouseInputs |
                          ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar);

  debug_imgui_text_ = debug_imgui_->add_element<imgui_text>();
  AE_ASSERT_NULLPTR(debug_imgui_text_);

  unique_ref<imgui_window> menu = imgui_window::create("Example Menu");
  AE_ASSERT_NULLPTR(menu);

  menu->add_element<imgui_text>("An object based ImGui wrapper");
  menu->add_element<imgui_separator>();
  menu->add_element<imgui_checkbox>("Enabled", true);
  menu->add_element<imgui_slider_float>("Amount", 0.5f, 0.f, 1.f);
  menu->add_element<imgui_button>("Apply");

  unique_ref<imgui_window> child = imgui_window::create("Child Menu");
  AE_ASSERT_NULLPTR(child);

  child->set_size(vec2<>(300.f, 150.f));
  child->add_element<imgui_text>("Owned as a child of the example menu");
  child->set_flags_as_child(ImGuiChildFlags_Borders);

  menu->push_child(std::move(child));

  imgui_manager::get()->push_window(std::move(debug_imgui_ref));
  imgui_manager::get()->push_window(std::move(menu));

  frame_limiter* fl = window_manager::get()->get_frame_limiter();
  fl->set(240);

  window_manager::get()->set_vsync(true);
}

/// @protected
void runtime::update(float dt) {
  debug_imgui_text_->set(std::format("FPS: {} ({:.4f}MS)\nMEM: {:.4f}MiB", running_fps_, dt,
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
