// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include "application.h"

#include <aether/runtime_launch.h>

namespace aether {

void runtime_launch() {
  application app;
  app.run();
}

} // namespace aether