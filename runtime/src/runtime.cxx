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

  ImGui::CreateContext();
  ImGui::StyleColorsDark();

  ImGui_ImplSDL3_InitForOpenGL(this->get_window()->sdl(), this->get_renderer()->gl_ctx());
  ImGui_ImplOpenGL3_Init("#version 330 core");

  ImGuiIO& io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
  io.IniFilename = nullptr;

  this->set_target_fps(240);
  this->get_window()->set_vsync(true);

  return true;
}

void runtime::update(float dt) {
  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplSDL3_NewFrame();

  ImGui::NewFrame();
  ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(), ImGuiDockNodeFlags_PassthruCentralNode);

  ImGui::SetNextWindowPos(ImVec2{5.f, 5.f});
  ImGui::Begin("##debug", nullptr,
               ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove |
                 ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMouseInputs |
                 ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar);
  ImGui::Text("FPS: %.0f (%.4fMS)\nMEM: %zuB", 1.f / dt, dt, mem::current_bytes());
  ImGui::End();
}

void runtime::draw() {
  ImGui::Render();
  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void runtime_launch() {
  unique_ref<runtime> rt = application::create<runtime>();
  AE_ASSERT_NULLPTR(rt);
  rt->run();
}

} // namespace aether