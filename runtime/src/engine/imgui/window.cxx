// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/imgui/window.h>

namespace aether::imgui_scoped {

window::window(std::string_view title, bool* open_state, ImGuiWindowFlags flags) {
  ok_ = ImGui::Begin(title.data(), open_state, flags);
}

window::~window() {
  ImGui::End();
}

} // namespace aether::imgui_scoped