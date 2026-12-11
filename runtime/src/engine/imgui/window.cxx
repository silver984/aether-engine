// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/imgui/window.h>

namespace ImGui {

Window::Window(std::string_view title, bool* p_open, ImGuiWindowFlags flags) {
  ok_ = ImGui::Begin(title.data(), p_open, flags);
}

Window::~Window() {
  ImGui::End();
}

} // namespace ImGui