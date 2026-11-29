// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/macros.h>
#include <aether/runtime.h>

namespace aether {

bool runtime::init() {
  if (!application::init()) {
    return false;
  }

  strong_ref<gui_window> menu = gui_window::create("Example Menu");

  if (!menu) {
    return false;
  }

  menu->add_element<gui_text>("An object based ImGui wrapper");
  menu->add_element<gui_separator>();
  menu->add_element<gui_checkbox>("Enabled", true);
  menu->add_element<gui_slider_float>("Amount", 0.5f, 0.0f, 1.0f);
  menu->add_element<gui_button>("Apply");

  strong_ref<gui_window> child = gui_window::create("Child Menu");

  if (!child) {
    return false;
  }

  child->set_size(vec2<>(300.f, 150.f));
  child->add_element<gui_text>("Owned as a child of the example menu");
  menu->push_child(child);

  this->get_gui_manager()->push_window(menu);
  this->set_target_fps(240);
  this->get_window()->set_vsync(true);

  return true;
}

void runtime_launch() {
  unique_ref<runtime> rt = application::create<runtime>();
  AE_ASSERT_NULLPTR(rt);
  rt->run();
}

} // namespace aether
