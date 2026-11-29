// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_RUNTIME_EXAMPLES_UI_EXAMPLE_H_
#define AETHER_RUNTIME_EXAMPLES_UI_EXAMPLE_H_

#include <aether/ui/ui.h>

namespace aether::examples {

inline bool add_ui_example(ui::manager& manager) {
  strong_ref<ui::window> menu = ui::window::create("Example Menu");
  if (!menu) {
    return false;
  }

  menu->set_position(vec2<float>(10.0f, 10.0f));
  menu->set_size(vec2<float>(400.0f, 300.0f));
  menu->add_text("An object based ImGui wrapper");
  menu->separator();
  menu->add_checkbox("Enabled", true);
  menu->add_slider_float("Amount", 0.5f, 0.0f, 1.0f);
  menu->add_button("Apply");

  strong_ref<ui::window> child = ui::window::create("Child Menu");
  if (!child) {
    return false;
  }
  child->add_text("Owned as a child of the example menu");
  menu->add_child(child);
  manager.add_ui(menu);
  return true;
}

} // namespace aether::examples

#endif // AETHER_RUNTIME_EXAMPLES_UI_EXAMPLE_H_
