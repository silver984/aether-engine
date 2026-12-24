/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "assert.hpp"

#include <cstdlib>
#include <filesystem>
#include <print>

namespace fs = std::filesystem;

namespace aether {

void assertion(char const* expr, std::source_location loc) {
  constexpr char const* fmt = R"([Aether] Assertion failed!
Expression: {}
From: "{}" at line #{})";
  std::string const     fn  = fs::path(loc.file_name()).filename().string();
  std::println(stderr, fmt, expr, fn, loc.line());
  std::abort();
}

}
