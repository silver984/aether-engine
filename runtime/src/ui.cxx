// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/ui/ui.h>

#include <imgui.h>

#include <algorithm>

namespace aether::ui {

void text::draw() {
  ImGui::TextUnformatted(value_.data(), value_.data() + value_.size());
}

void separator::draw() {
  ImGui::Separator();
}

void button::draw() {
  was_clicked_ = ImGui::Button(label_.c_str());
}

void checkbox::draw() {
  ImGui::Checkbox(label_.c_str(), &value_);
}

slider_float::slider_float(std::string_view label, float value, float minimum, float maximum)
  : label_(label)
  , value_(std::clamp(value, minimum, maximum))
  , minimum_(minimum)
  , maximum_(maximum) {
}

void slider_float::draw() {
  ImGui::SliderFloat(label_.c_str(), &value_, minimum_, maximum_);
}

void slider_float::set_value(float value) {
  value_ = std::clamp(value, minimum_, maximum_);
}

strong_ref<window> window::create(std::string_view title) {
  window* ptr = mem::alloc<window>(title);
  if (!ptr) {
    return nullptr;
  }

  strong_ref<window> out(ptr);
  if (!out) {
    mem::free(ptr);
  }
  return out;
}

strong_ref<text> window::add_text(std::string_view value) {
  strong_ref<text> out = create_element<text>(value);
  elements_.emplace_back(out);
  return out;
}

void window::separator() {
  elements_.emplace_back(create_element<aether::ui::separator>());
}

strong_ref<button> window::add_button(std::string_view label) {
  strong_ref<button> out = create_element<button>(label);
  elements_.emplace_back(out);
  return out;
}

strong_ref<checkbox> window::add_checkbox(std::string_view label, bool value) {
  strong_ref<checkbox> out = create_element<checkbox>(label, value);
  elements_.emplace_back(out);
  return out;
}

strong_ref<slider_float> window::add_slider_float(std::string_view label, float value,
                                                  float minimum, float maximum) {
  strong_ref<slider_float> out = create_element<slider_float>(label, value, minimum, maximum);
  elements_.emplace_back(out);
  return out;
}

void window::add_child(strong_ref<window> const& child) {
  if (child && child.get() != this) {
    children_.push_back(child);
  }
}

void window::draw() {
  if (!visible_) {
    return;
  }

  ImGui::SetNextWindowPos(ImVec2(position_.x, position_.y), ImGuiCond_Always);
  ImGui::SetNextWindowSize(ImVec2(size_.x, size_.y), ImGuiCond_Always);
  if (ImGui::Begin(title_.c_str(), &visible_)) {
    for (strong_ref<element> const& value : elements_) {
      value->draw();
    }
    for (strong_ref<window> const& child : children_) {
      child->draw();
    }
  }
  ImGui::End();
}

void manager::add_ui(strong_ref<window> const& value) {
  if (value) {
    windows_.push_back(value);
  }
}

void manager::draw() {
  for (strong_ref<window> const& value : windows_) {
    value->draw();
  }
}

} // namespace aether::ui
