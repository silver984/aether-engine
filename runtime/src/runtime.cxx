// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include "../examples/ui_example.h"
#include <aether/macros.h>
#include <aether/runtime.h>

namespace aether {

bool runtime::init() {
  if (!application::init()) {
    return false;
  }
  this->set_target_fps(240);
  this->get_window()->set_vsync(true);

  return examples::add_ui_example(*get_ui_manager());
}

void runtime::update(float dt) {
  application::update(dt);

  get_ui_manager()->draw();
}

void runtime_launch() {
  unique_ref<runtime> rt = application::create<runtime>();
  AE_ASSERT_NULLPTR(rt);
  rt->run();
}

} // namespace aether
