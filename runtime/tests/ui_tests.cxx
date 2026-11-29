// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/ui/ui.h>

int main() {
  aether::strong_ref<aether::ui::window> menu = aether::ui::window::create("Test Menu");
  if (!menu) {
    return 1;
  }

  menu->set_size(aether::vec2<float>(320.0f, 240.0f));
  menu->set_position(aether::vec2<float>(12.0f, 24.0f));
  if (menu->size().x != 320.0f || menu->position().y != 24.0f) {
    return 2;
  }

  aether::strong_ref<aether::ui::checkbox> toggle = menu->add_checkbox("Toggle", true);
  if (!toggle || !toggle->value()) {
    return 3;
  }
  toggle->set_value(false);

  aether::strong_ref<aether::ui::slider_float> slider =
    menu->add_slider_float("Amount", 0.5f, 0.0f, 1.0f);
  if (!slider || slider->value() != 0.5f) {
    return 4;
  }
  slider->set_value(2.0f);
  if (slider->value() != 1.0f) {
    return 5;
  }

  return 0;
}
