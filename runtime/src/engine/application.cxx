// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/application.h>

#include <aether/macros.h>

#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_sdl3.h>

#include <chrono>

namespace aether {

class delta_calculator final {
 public:
  delta_calculator() { last_ = std::chrono::steady_clock::now(); }

  void sample() {
    auto const                         now = std::chrono::steady_clock::now();
    std::chrono::duration<float> const diff(now - last_);
    val_  = diff.count();
    last_ = now;
  }

  float get() { return val_; }

 private:
  std::chrono::time_point<std::chrono::steady_clock> last_;
  float                                              val_{};
};

frame_limiter::frame_limiter(std::uint64_t target_fps) {
  next_frame_ns_ = SDL_GetTicksNS();
  set(target_fps);
}

void frame_limiter::set(std::uint64_t val) {
  target_fps_ = val;
  frame_ns_   = 1'000'000'000 / target_fps_; // 1S / FPS
}

void frame_limiter::sync() {
  next_frame_ns_ += frame_ns_;
  std::uint64_t now_ns = SDL_GetTicksNS();
  if (now_ns < next_frame_ns_) {
    SDL_DelayPrecise(next_frame_ns_ - now_ns);
    return;
  }
  // fell behind, dont burst to catch up
  next_frame_ns_ = now_ns;
}

void frame_limiter::delay() {
  constexpr std::uint64_t DELAY_NS = 100'000'000; // 100MS
  SDL_DelayNS(DELAY_NS);
  next_frame_ns_ = SDL_GetTicksNS();              // dont burst on restore
}

application::~application() {
  gui_manager_.release();

  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplSDL3_Shutdown();
  ImGui::DestroyPlatformWindows();
  ImGui::DestroyContext();

  renderer_.release();
  window_.release();
}

void application::run() {
  frame_limiter_ = unique_ref<frame_limiter>(mem::alloc<frame_limiter>(target_fps()));
  AE_ASSERT_NULLPTR(frame_limiter_);

  delta_calculator dt;

  while (window_->is_running()) {
    dt.sample();
    window_->poll_events();

    if (window_->is_minimized()) {
      frame_limiter_->delay();
      continue;
    }

    update(dt.get());
    draw();

    window_->swap_buffers();
    frame_limiter_->sync();
  }

  frame_limiter_.release();
}

bool application::init() {
  window_ = window::create(window_title(), window_size());

  if (!window_) {
    return false;
  }

  window_->set_minimum_size(minimum_window_size());
  renderer_ = renderer::create(*window_->sdl());

  if (!renderer_) {
    return false;
  }

  if (!ImGui::CreateContext()) {
    return false;
  }

  ImGui::StyleColorsDark();

  if (!ImGui_ImplSDL3_InitForOpenGL(window_->sdl(), renderer_->gl_ctx()) ||
      !ImGui_ImplOpenGL3_Init("#version 330 core")) {
    return false;
  }

  ImGuiIO& io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
  io.IniFilename = nullptr;

  gui_manager_ = unique_ref<gui_manager>(mem::alloc<gui_manager>());

  if (!gui_manager_) {
    return false;
  }

  return true;
}

void application::update(float dt) {
  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplSDL3_NewFrame();
  ImGui::NewFrame();
  gui_manager_->update();
  ImGui::ShowDemoWindow();
}

void application::draw() {
  renderer_->clear();
  ImGui::Render();
  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
  ImGui::UpdatePlatformWindows();
  ImGui::RenderPlatformWindowsDefault();
  SDL_GL_MakeCurrent(window_->sdl(), renderer_->gl_ctx());
}

} // namespace aether