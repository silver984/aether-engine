// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/gui.h>
#include <aether/engine/gui/window.h>
#include <aether/engine/mem.h>

namespace aether {

gui_window::gui_window(std::string_view title) {
  set_title(title);
}

strong_ref<gui_window> gui_window::create(std::string_view title) {
  gui_window* ptr = mem::alloc<gui_window>(title);
  if (!ptr) {
    return nullptr;
  }
  strong_ref<gui_window> out(ptr);
  if (!out) {
    mem::free(ptr);
  }
  return out;
}

void gui_window::set_position(vec2<> pos) {
  if (pos_ != pos) {
    pos_       = pos;
    pos_dirty_ = true;
  }
}

void gui_window::set_size(vec2<> size) {
  if (size_ != size) {
    size_       = size;
    size_dirty_ = true;
  }
}

void gui_window::invoke_body() {
  if (!is_visible_) {
    return;
  }

  if (pos_dirty_) {
    ImVec2 const pos = is_pos_abs_ ? ImVec2(pos_.x, pos_.y) : ImGui::GetMainViewport()->Pos + pos_;
    ImGui::SetNextWindowPos(pos, ImGuiCond_Always);
    pos_dirty_ = false;
  }

  if (ImGui::Begin(title_.c_str(), &is_visible_, std::to_underlying(flags_))) {
    body_fn_(this);
  }

  ImGui::End();
}

} // namespace aether