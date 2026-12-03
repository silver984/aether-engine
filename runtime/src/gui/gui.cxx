// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/gui/gui.h>
#include <aether/macros.h>

#include <imgui.h>

#include <algorithm>

namespace aether {

void gui_text::update() {
  ImGui::TextUnformatted(str_.c_str(), str_.data() + str_.size());
}

void gui_separator::update() {
  ImGui::Separator();
}

void gui_button::update() {
  was_clicked_ = ImGui::Button(this->str_.c_str());
}

void gui_checkbox::update() {
  ImGui::Checkbox(this->str_.c_str(), &val_);
}

gui_slider_float::gui_slider_float(std::string_view str, float val, float min, float max)
  : gui_text(str)
  , val_(std::clamp(val, min, max))
  , min_(min)
  , max_(max) {
}

void gui_slider_float::update() {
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

bool gui_window::remove_element(gui_element* ptr) {
  auto it = std::ranges::find_if(elements_, [ptr](unique_ref<gui_element>& element) -> bool {
    return element.get() == ptr;
  });
  if (it == elements_.end()) {
    return false;
  }
  elements_.erase(it);
  return true;
}

strong_ref<gui_window> gui_window::push_child(strong_ref<gui_window> child) {
  AE_ASSERT_NULLPTR(child);
  AE_ASSERT(child != this->strong_self());
  AE_ASSERT(!child->is_ancestor(this->strong_self()));
  AE_ASSERT(!std::ranges::contains(children_, child));
  children_.push_back(child);
  child->parent_ = this->strong_self();
  return child;
}

void gui_window::update() {
  constexpr vec2<> empty_vec2;

  if (!parent_.is_expired()) {
    if (pos_ != empty_vec2) {
      ImGui::SetCursorPos(ImVec2(pos_.x, pos_.y));
      pos_ = empty_vec2;
    }

    if (ImGui::BeginChild(title_.c_str(), ImVec2(size_.x, size_.y), imgui_flags_as_child_)) {
      update_contents();
    }

    ImGui::EndChild();
    return;
  }

  if (!is_visible_) {
    return;
  }

  if (pos_ != empty_vec2) {
    ImGui::SetNextWindowPos(ImVec2(pos_.x, pos_.y), ImGuiCond_Always);
    pos_ = empty_vec2;
  }

  if (size_ != empty_vec2) {
    ImGui::SetNextWindowSize(ImVec2(size_.x, size_.y), ImGuiCond_Always);
    size_ = empty_vec2;
  }

  if (ImGui::Begin(title_.c_str(), &is_visible_, imgui_flags_)) {
    update_contents();
  }

  ImGui::End();
}

void gui_window::update_contents() {
  for (unique_ref<gui_element>& element : elements_) {
    element->call_update();
  }
  for (strong_ref<gui_window>& child : children_) {
    child->update();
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

unique_ref<gui_manager> gui_manager::create() {
  gui_manager* ptr = mem::alloc<gui_manager>();
  if (!ptr) {
    return nullptr;
  }
  unique_ref<gui_manager> out(ptr);
  if (!out) {
    mem::free(ptr);
  }
  return out;
}

void gui_manager::push_window(strong_ref<gui_window> obj) {
  AE_ASSERT_NULLPTR(obj);
  windows_.push_back(obj);
}

void gui_manager::update() {
  for (strong_ref<gui_window>& obj : windows_) {
    obj->update();
  }
}

} // namespace aether
