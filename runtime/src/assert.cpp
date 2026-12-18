/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "assert.h"

#ifdef AETH_DBG
  #include <cstdlib>
  #include <print>

namespace aeth {

void assertfail(char const* expr, char const* msg, std::source_location loc) {
  constexpr char const* fmtnomsg = R"([Aether] Assertion failed!
Expression: {}
From: "{}" at line #{})";
  constexpr char const* fmtmsg   = R"([Aether] Assertion failed!
Expression: {} ("{}")
From: "{}" at line #{})";
  if (!msg) {
    std::println(stderr, fmtnomsg, expr, loc.file_name(), loc.line());
  } else {
    std::println(stderr, fmtmsg, expr, msg, loc.file_name(), loc.line());
  }
  std::abort();
}

} // namespace aeth
#endif // AETH_DBG