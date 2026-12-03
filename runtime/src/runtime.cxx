// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/macros.h>
#include <aether/runtime.h>

#include <imgui.h>

#include <format>

namespace aether {

void runtime::launch() {
  unique_ref<runtime> rt = application::create<runtime>();
  AE_ASSERT_NULLPTR(rt);
  rt->run();
}

bool runtime::init() {
  if (!application::init()) {
    return false;
  }

  debug_imgui_ = imgui_window::create("##debug");
  debug_imgui_->set_flags(ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove |
                          ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMouseInputs |
                          ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar);
  debug_imgui_text_ = debug_imgui_->add_element<imgui_text>();

  strong_ref<imgui_window> menu = imgui_window::create("Example Menu");
  menu->add_element<imgui_text>("An object based ImGui wrapper");
  menu->add_element<imgui_separator>();
  menu->add_element<imgui_checkbox>("Enabled", true);
  menu->add_element<imgui_slider_float>("Amount", 0.5f, 0.f, 1.f);
  menu->add_element<imgui_button>("Apply");

  strong_ref<imgui_window> child = imgui_window::create("Child Menu");
  child->set_size(vec2<>(300.f, 150.f));
  child->add_element<imgui_text>("Owned as a child of the example menu");
  child->set_flags_as_child(ImGuiChildFlags_Borders);

  menu->push_child(child);

  this->get_imgui_manager()->push_window(debug_imgui_);
  this->get_imgui_manager()->push_window(menu);

  this->set_target_fps(240);
  // this->get_window()->set_vsync(true);

  return true;
}

void runtime::update(float dt) {
  debug_imgui_text_->set(std::format("FPS: {} ({:.4f}MS)\nMEM: {:.4f}MiB", running_fps_, dt,
                                     mem::current_bytes() / 1024.f / 1024.f));

  application::update(dt);

  elapsed_since_second_ += dt;

  while (elapsed_since_second_ >= 1.f) {
    running_fps_         = frames_since_second_;
    frames_since_second_ = 0;
    elapsed_since_second_ -= 1.f;
  }
}

void runtime::draw() {
  application::draw();
  ++frames_since_second_;
}

} // namespace aether
