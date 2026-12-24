/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "assert.h"

#ifdef AETH_DBG
  #include <cstdlib>
  #include <filesystem>
  #include <print>

namespace fs = std::filesystem;

namespace aeth {

constexpr char const* fmt = R"([Aether] Assertion failed!
Expression: {}
From: "{}" at line #{})";

void assertfail(char const* expr, std::source_location loc) {
  std::string const filename = fs::path(loc.file_name()).filename().string();
  std::println(stderr, fmt, expr, filename, loc.line());
  std::abort();
}

} /* namespace aether */
#endif /* AETH_DBG */