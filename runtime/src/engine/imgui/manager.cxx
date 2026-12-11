// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/core/gl_manager.h>
#include <aether/engine/core/window_manager.h>
#include <aether/engine/imgui/manager.h>
#include <aether/macros.h>

#include <imgui_impl_opengl3.h>
#include <imgui_impl_sdl3.h>

namespace aether {

void imgui_manager::init() {
  AETH_ASSERT_NULL(ImGui::CreateContext());
  AETH_ASSERT(ImGui_ImplSDL3_InitForOpenGL(window_manager::get()->sdl_handle(),
                                           reinterpret_cast<void*>(gl_manager::get()->ctx())));
  AETH_ASSERT(ImGui_ImplOpenGL3_Init("#version 330 core"));
  ImGuiIO& io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
  io.IniFilename = nullptr;
}

void imgui_manager::shutdown() {
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplSDL3_Shutdown();

  ImGui::DestroyPlatformWindows();
  ImGui::DestroyContext();
}

void imgui_manager::update(float dt) {
  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplSDL3_NewFrame();

  ImGui::GetIO().DeltaTime = dt;
  ImGui::NewFrame();
}

void imgui_manager::draw() {
  ImGui::Render();

  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

  ImGui::UpdatePlatformWindows();
  ImGui::RenderPlatformWindowsDefault();
}

void imgui_manager::process_event(SDL_Event const& e) {
  ImGui_ImplSDL3_ProcessEvent(&e);
}

} // namespace aether