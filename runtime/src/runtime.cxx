// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/macros.h>
#include <aether/runtime.h>

namespace aether {

void runtime_launch() {
  unique_ref<runtime> rt = application::create<runtime>();
  AE_ASSERT_NULLPTR(rt);
  rt->run();
}

} // namespace aether