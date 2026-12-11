// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/core/window_manager.h>
#include <aether/funkin/runtime.h>

#include <imgui.h>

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
