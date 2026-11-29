// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/macros.h>
#include <aether/runtime.h>

#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_sdl3.h>

namespace aether {

bool runtime::init() {
  if (!application::init()) {
    return false;
  }
  this->set_target_fps(240);
  this->get_window()->set_vsync(true);
  return true;
}

void runtime::update(float dt) {
  application::update(dt);

  ImGuiViewport* vp = ImGui::GetMainViewport();
  ImGui::SetNextWindowPos(ImVec2(vp->Pos.x + 5.f, vp->Pos.y + 5.f), ImGuiCond_FirstUseEver);
  ImGui::Begin("##debug", nullptr,
               ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove |
                 ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMouseInputs |
                 ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar);
  ImGui::Text("FPS: %.0f (%.4fMS)\nMEM: %zuB", 1.f / dt, dt, mem::current_bytes());
  ImGui::End();

  static bool show_test_window = true;

  if (!show_test_window) {
    return;
  }

  ImGui::SetNextWindowPos(ImVec2(10.f, 10.f), ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowSize(ImVec2(400.f, 300.f), ImGuiCond_FirstUseEver);
  ImGui::Begin("Aether Test Window", &show_test_window);

  ImGui::Text("Multi-Viewport Test");
  ImGui::Separator();
  ImGui::Text("if you can see this, rendering works");

  static bool  enabled = true;
  static float value   = 0.5f;
  static int   counter = 0;

  ImGui::Checkbox("Enabled", &enabled);
  ImGui::SliderFloat("Value", &value, 0.0f, 1.0f);

  if (ImGui::Button("Increment")) {
    ++counter;
  }

  ImGui::SameLine();
  ImGui::Text("Counter: %d", counter);

  ImGui::End();
}

void runtime_launch() {
  unique_ref<runtime> rt = application::create<runtime>();
  AE_ASSERT_NULLPTR(rt);
  rt->run();
}

} // namespace aether