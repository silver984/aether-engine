// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/gui/gui.h>
#include <aether/macros.h>

#include <imgui.h>

#include <algorithm>

namespace aether {

void gui_text::draw() {
  ImGui::TextUnformatted(str_.c_str(), str_.data() + str_.size());
}

void gui_separator::draw() {
  ImGui::Separator();
}

void gui_button::draw() {
  was_clicked_ = ImGui::Button(this->str_.c_str());
}

void gui_checkbox::draw() {
  ImGui::Checkbox(this->str_.c_str(), &val_);
}

gui_slider_float::gui_slider_float(std::string_view str, float val, float min, float max)
  : gui_text(str)
  , val_(std::clamp(val, min, max))
  , min_(min)
  , max_(max) {
}

void gui_slider_float::draw() {
  ImGui::SliderFloat(this->str_.c_str(), &val_, min_, max_);
}

void gui_slider_float::set_value(float val) {
  val_ = std::clamp(val, min_, max_);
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

gui_window* gui_window::push_child(strong_ref<gui_window> child) {
  AE_ASSERT_NULLPTR(child);
  AE_ASSERT(child.get() != this && !is_ancestor(child));
  // child must have no parent. no functionality to remove child yet
  AE_ASSERT(child->parent_.is_expired());
  auto& ref    = children_.emplace_back(std::move(child));
  ref->parent_ = this->strong_self();
  return ref.get();
}

void gui_window::draw() {
  constexpr vec2<> empty_vec2;

  if (!parent_.is_expired()) {
    if (pos_ != empty_vec2) {
      ImGui::SetCursorPos(ImVec2(pos_.x, pos_.y));
      pos_ = empty_vec2;
    }

    if (ImGui::BeginChild(title_.c_str(), ImVec2(size_.x, size_.y), ImGuiChildFlags_Borders)) {
      draw_contents();
    }

    ImGui::EndChild();
    return;
  }

  if (!is_visible_) {
    return;
  }

  if (pos_ != empty_vec2) {
    ImGui::SetNextWindowPos(ImVec2(pos_.x, pos_.y), ImGuiCond_Once);
    pos_ = empty_vec2;
  }

  if (size_ != empty_vec2) {
    ImGui::SetNextWindowSize(ImVec2(size_.x, size_.y), ImGuiCond_Once);
    size_ = empty_vec2;
  }

  if (ImGui::Begin(title_.c_str(), &is_visible_)) {
    draw_contents();
  }

  ImGui::End();
}

void gui_window::draw_contents() {
  for (unique_ref<gui_element>& element : elements_) {
    element->call_draw();
  }
  for (strong_ref<gui_window>& child : children_) {
    child->draw();
  }
}

bool gui_window::is_ancestor(strong_ref<gui_window> const& other) {
  strong_ref<gui_window> p = parent();
  while (p) {
    if (p == other) {
      return true;
    }
    p = p->parent();
  }
  return false;
}

void gui_manager::push_window(strong_ref<gui_window> obj) {
  AE_ASSERT_NULLPTR(obj);
  windows_.push_back(obj);
}

void gui_manager::draw() {
  for (strong_ref<gui_window>& obj : windows_) {
    obj->draw();
  }
}

} // namespace aether
