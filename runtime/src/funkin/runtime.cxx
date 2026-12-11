// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/core/window_manager.h>
#include <aether/engine/imgui.h>
#include <aether/engine/imgui/window.h>
#include <aether/funkin/runtime.h>

#include <format>
#include <string>

namespace aether {

void funkin_runtime::launch() {
  funkin_runtime rt = basic_application::create<funkin_runtime>();
  rt.run();
}

void funkin_runtime::init() {
  basic_application::init();
  window_manager::get()->set_vsync(true);
}

void funkin_runtime::update(float dt) {
  float const heap_usage       = mem::heap_size() / 1024.f / 1024.f;
  float const total_heap_usage = mem::total_heap_size() / 1024.f / 1024.f;

  vec2<> const window_pos = vec2<>(5.f, 5.f) + ImGui::GetMainViewport()->Pos;
  ImGui::SetNextWindowPos(window_pos);

  {
    imgui_scoped::window const dbg("##debug", nullptr,
                                   ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove |
                                     ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMouseInputs |
                                     ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar);
    if (dbg) {
      std::string const dbg_txt = std::format("FPS: {} ({:.4f}MS)\nMEM: {:.2f}MiB / {:.2f}MiB",
                                              running_fps_, dt, heap_usage, total_heap_usage);
      ImGui::Text("%s", dbg_txt.c_str());
    }
  }

  elapsed_since_second_ += dt;

  while (elapsed_since_second_ >= 1.f) {
    running_fps_         = frames_since_second_;
    frames_since_second_ = 0;
    elapsed_since_second_ -= 1.f;
  }
}

void funkin_runtime::draw() {
  ++frames_since_second_;
}

} // namespace aether
