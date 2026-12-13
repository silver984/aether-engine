// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include "application.h"
#include "delta_time_helper.h"
#include "frame_pacer.h"
#include "mem.h"

#include <aether/embed/no_name_37_Regular_otf.h>

#include <glad/glad.h>
#include <imgui.h>

#include <imgui_impl_opengl3.h>
#include <imgui_impl_sdl3.h>

namespace aether {

application::application() {
  _init();
}

application::~application() {
  _shutdown();
}

void application::run() {
  frame_pacer       fp(240);
  delta_time_helper dt;

  while (_is_running) {
    dt.sample();

    _poll_events();
    _update(dt.get());
    _draw();

    if (!_is_minimized) fp.sync();
    else {
      // check if there are imgui viewports
      // nap if there is only the main viewport
      if (ImGui::GetPlatformIO().Viewports.Size == 1) fp.nap();
      else
        fp.sync();
    }
  }
}

void application::_init() {
  SDL_Init(SDL_INIT_VIDEO);

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

  _sdl_window = SDL_CreateWindow("Aether Engine for Friday Night Funkin'", 1280, 720, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
  SDL_SetWindowMinimumSize(_sdl_window, 800, 600);

  _sdl_gl_ctx = SDL_GL_CreateContext(_sdl_window);
  gladLoadGLLoader((GLADloadproc) SDL_GL_GetProcAddress);
  SDL_GL_MakeCurrent(_sdl_window, _sdl_gl_ctx);

  // turn on vsync
  SDL_GL_SetSwapInterval(1);

  ImGui::CreateContext();

  ImGui_ImplSDL3_InitForOpenGL(_sdl_window, _sdl_gl_ctx);
  ImGui_ImplOpenGL3_Init("#version 330 core");

  ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
  ImGui::GetIO().IniFilename = nullptr;

  ImGui::GetStyle().FontSizeBase      = 12.f;
  ImGui::GetStyle().WindowPadding     = ImVec2(10.f, 10.f);
  ImGui::GetStyle().ScrollbarSize     = 8.f;
  ImGui::GetStyle().ScrollbarRounding = 0.f;
  ImGui::GetStyle().ScrollbarPadding  = 0.f;

  ImFontConfig font_cfg;
  font_cfg.FontDataOwnedByAtlas = false;
  ImGui::GetIO().Fonts->AddFontFromMemoryTTF((void*) embed::no_name_37_Regular_otf, sizeof(embed::no_name_37_Regular_otf), 0.f, &font_cfg);

  _is_running   = true;
  _is_minimized = false;
}

void application::_shutdown() {
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplSDL3_Shutdown();

  ImGui::DestroyPlatformWindows();
  ImGui::DestroyContext();

  SDL_GL_DestroyContext(_sdl_gl_ctx);
  SDL_DestroyWindow(_sdl_window);
  SDL_Quit();
}

void application::_poll_events() {
  SDL_Event e;

  while (SDL_PollEvent(&e)) {
    ImGui_ImplSDL3_ProcessEvent(&e);

    switch (e.type) {
    case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
      if (e.window.windowID == SDL_GetWindowID(_sdl_window)) _is_running = false;
      break;
    case SDL_EVENT_QUIT:             _is_running = false; break;
    case SDL_EVENT_WINDOW_MINIMIZED: _is_minimized = true; break;
    case SDL_EVENT_WINDOW_RESTORED:  _is_minimized = false; break;
    }
  }
}

void application::_update(float dt) {
  _fd.update(dt);

  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplSDL3_NewFrame();

  ImGui::NewFrame();

  ImVec2 const vp_pos = ImGui::GetMainViewport()->Pos;
  ImGui::SetNextWindowPos(ImVec2(vp_pos.x + 5.f, vp_pos.y + 5.f));

  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(5.f, 5.f));

  if (ImGui::Begin("##aether-debug", nullptr,
                   ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoInputs)) {
    float const heap_size       = mem::heap_size() / 1024.f / 1024.f;
    float const total_heap_size = mem::total_heap_size() / 1024.f / 1024.f;
    ImGui::Text("FPS: %u (%.2fMS)\nMEM: %.2fMiB / %.2fMiB", _fd.evaluated_fps(), dt * 1000.f, heap_size, total_heap_size);
  }

  ImGui::End();
  ImGui::PopStyleVar();

  ImGui::SetNextWindowPos(ImVec2(vp_pos.x + 20.f, vp_pos.y + 20.f), ImGuiCond_Once);
  ImGui::SetNextWindowSize(ImVec2(600.f, 300.f), ImGuiCond_Once);

  static bool show_console = true;

  if (show_console) {
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.f, 0.f));

    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.f, 0.f, 0.f, 1.f));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.5f, 0.5f, 0.5f, 0.5f));

    ImGui::PushStyleColor(ImGuiCol_ResizeGrip, 0.f);
    ImGui::PushStyleColor(ImGuiCol_ResizeGripActive, 0.f);
    ImGui::PushStyleColor(ImGuiCol_ResizeGripHovered, 0.f);

    char const*  title      = "Aether Console";
    ImVec2 const title_size = ImGui::CalcTextSize(title);

    constexpr float padding = 8.f;
    ImVec2 const    titlebar_size(title_size.x + padding, title_size.y + padding);

    ImGui::SetNextWindowSizeConstraints(titlebar_size, ImVec2(FLT_MAX, FLT_MAX));

    if (ImGui::Begin("##aether-console", &show_console,
                     ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse)) {
      ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(1.f, 1.f, 1.f, 1.f));

      if (ImGui::BeginChild("##titlebar", ImVec2(ImGui::GetWindowWidth(), titlebar_size.y), ImGuiChildFlags_None,
                            ImGuiWindowFlags_NoScrollbar)) {
        ImGui::SetCursorPos(ImVec2(padding / 2.f, padding / 2.f));
        ImGui::TextColored(ImVec4(0.f, 0.f, 0.f, 1.f), "%s", title);
      }

      ImGui::EndChild();
      ImGui::PopStyleColor();

      if (ImGui::BeginChild("##body", ImGui::GetWindowSize(), ImGuiChildFlags_None)) { ImGui::Text("sdlakhjdaskdljh"); }

      ImGui::EndChild();
    }

    ImGui::End();
    ImGui::PopStyleColor(5);
    ImGui::PopStyleVar();
  }

  ImGui::ShowDemoWindow();
}

void application::_draw() {
  if (!_is_minimized) glClear(GL_COLOR_BUFFER_BIT);

  ImGui::Render();

  if (!_is_minimized) ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

  ImGui::UpdatePlatformWindows();
  ImGui::RenderPlatformWindowsDefault();

  if (!_is_minimized) {
    SDL_GL_MakeCurrent(_sdl_window, _sdl_gl_ctx);
    SDL_GL_SwapWindow(_sdl_window);
  }

  _fd.increment();
}

} // namespace aether