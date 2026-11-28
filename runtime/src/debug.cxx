// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/debug.h>

#include <cstdio>
#include <cstdlib>

namespace aether {

void assertion_failure(char const* expr, std::source_location loc) {
  std::fprintf(stderr,
               "[aether] assertion failed\n"
               "expression: %s\n"
               "%s\n"
               "%s : %u\n",
               expr, loc.file_name(), loc.function_name(), loc.line());
  std::abort();
}

} // namespace aether