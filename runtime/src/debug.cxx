// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/debug.h>

#ifdef AETH_DBG

  #include <cstdlib>
  #include <print>

namespace aether {

void assertion_failure(char const* expr, char const* msg, std::source_location loc) {
  constexpr char const* fmt_no_msg = R"([Aether] Assertion failed!
Expression: {}
From: "{}" at line #{})";

  constexpr char const* fmt_msg = R"([Aether] Assertion failed!
Expression: {} ("{}")
From: "{}" at line #{})";

  if (!msg) {
    std::println(stderr, fmt_no_msg, expr, loc.file_name(), loc.line());
  } else {
    std::println(stderr, fmt_msg, expr, msg, loc.file_name(), loc.line());
  }

  std::abort();
}

} // namespace aether

#endif // AETH_DBG