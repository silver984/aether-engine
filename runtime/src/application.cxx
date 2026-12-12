// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include "application.h"
#include "delta_time_helper.h"
#include "frame_pacer.h"

#include <aether/embed/no_name_37_Light_otf.h>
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

    if (_is_minimized) {
      fp.nap();
      continue;
    }

    _update(dt.get());
    _draw(fp);
  }
}

SDL_HitTestResult application::_hit_test_callback(SDL_Window* window, SDL_Point const* area, void*) {
  int w, h;
  SDL_GetWindowSize(window, &w, &h);

  bool const left   = area->x < _border_size_px;
  bool const right  = area->x >= w - _border_size_px;
  bool const top    = area->y < _border_size_px;
  bool const bottom = area->y >= h - _border_size_px;

  if (top && left) return SDL_HITTEST_RESIZE_TOPLEFT;
  if (top && right) return SDL_HITTEST_RESIZE_TOPRIGHT;
  if (bottom && left) return SDL_HITTEST_RESIZE_BOTTOMLEFT;
  if (bottom && right) return SDL_HITTEST_RESIZE_BOTTOMRIGHT;
  if (left) return SDL_HITTEST_RESIZE_LEFT;
  if (right) return SDL_HITTEST_RESIZE_RIGHT;
  if (top) return SDL_HITTEST_RESIZE_TOP;
  if (bottom) return SDL_HITTEST_RESIZE_BOTTOM;

  constexpr uint32_t btns_width = 100;
  if (area->y < _titlebar_size_px && area->x < (w - btns_width)) return SDL_HITTEST_DRAGGABLE;
  return SDL_HITTEST_NORMAL;
}

void application::_init() {
  SDL_Init(SDL_INIT_VIDEO);

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

  _sdl_window = SDL_CreateWindow("Aether Engine", 1280, 720 + _titlebar_size_px, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_BORDERLESS);
  SDL_SetWindowHitTest(_sdl_window, application::_hit_test_callback, nullptr);
  SDL_SetWindowMinimumSize(_sdl_window, 800, 600 + _titlebar_size_px);

  _sdl_gl_ctx = SDL_GL_CreateContext(_sdl_window);

  gladLoadGLLoader((GLADloadproc) SDL_GL_GetProcAddress);
  SDL_GL_MakeCurrent(_sdl_window, _sdl_gl_ctx);

  ImGui::CreateContext();

  ImGui_ImplSDL3_InitForOpenGL(_sdl_window, _sdl_gl_ctx);
  ImGui_ImplOpenGL3_Init("#version 330 core");

  ImGuiIO& io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
  io.IniFilename = nullptr;

  ImGui::GetStyle().FontSizeBase = (float) _font_size_px;

  {
    ImFontConfig font_cfg;
    font_cfg.FontDataOwnedByAtlas = false;
    io.Fonts->AddFontFromMemoryTTF((void*) embed::no_name_37_Regular_otf, sizeof(embed::no_name_37_Regular_otf), 0.f, &font_cfg);
  }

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
    case SDL_EVENT_QUIT:
      _is_running = false;
      break;
    case SDL_EVENT_WINDOW_MINIMIZED:
      _is_minimized = true;
      break;
    case SDL_EVENT_WINDOW_RESTORED:
      _is_minimized = false;
      break;
    }
  }
}

void application::_update(float dt) {
  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplSDL3_NewFrame();

  ImGui::NewFrame();

  ImGuiViewport* vp = ImGui::GetMainViewport();

  ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2((float) _titlebar_size_px, (float) _titlebar_size_px));

  ImGui::SetNextWindowPos(vp->Pos);
  ImGui::SetNextWindowSize(ImVec2(vp->Size.x, (float) _titlebar_size_px), ImGuiCond_Always);
  ImGui::SetNextWindowViewport(vp->ID);

  ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.f);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.f);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.f, 0.f));

  ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.5f, 0.5f, 0.5f, 0.5f));
  ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(1.f, 1.f, 1.f, 1.f));

  if (ImGui::Begin("##titlebar", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings)) {
    ImGui::SetCursorPos(ImVec2(5.f, (_titlebar_size_px / 2.f) - (_font_size_px / 2.f)));
    ImGui::TextColored(ImVec4(0.f, 0.f, 0.f, 1.f), "%s", SDL_GetWindowTitle(_sdl_window));
  }

  ImGui::End();

  ImGui::PopStyleColor(2);
  ImGui::PopStyleVar(4);

  ImGui::ShowDemoWindow();
}

void application::_draw(frame_pacer& fp) {
  glClear(GL_COLOR_BUFFER_BIT);

  ImGui::Render();

  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

  ImGui::UpdatePlatformWindows();
  ImGui::RenderPlatformWindowsDefault();

  SDL_GL_MakeCurrent(_sdl_window, _sdl_gl_ctx);
  SDL_GL_SwapWindow(_sdl_window);

  fp.sync();
}

} // namespace aether