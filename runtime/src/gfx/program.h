// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include "shader.h"

#include <cstdint>

namespace aether::gfx {

class program final {
  friend class program_guard;

 public:
  program() = default;

  program(program const&)            = delete;
  program& operator=(program const&) = delete;

  ~program() { release(); }

  void construct();
  void release();

  void attach_shader(shader const& s);
  void detach_shader(shader const& s);

  bool link();

 private:
  uint32_t _id = 0;
};

class program_guard final {
 public:
  program_guard(program const& p);
  ~program_guard();
};

} // namespace aether::gfx