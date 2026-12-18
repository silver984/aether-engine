// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include "shader.h"

#include <cstdint>

namespace aether {

class gl_program final {
  friend class gl_program_guard;

 public:
  gl_program() = default;

  gl_program(gl_program&& other);
  gl_program& operator=(gl_program&& other);

  gl_program(gl_program const&)            = delete;
  gl_program& operator=(gl_program const&) = delete;

  ~gl_program();

  static gl_program create();

  void release();

  void attach_shader(gl_shader const& s);
  void detach_shader(gl_shader const& s);

  bool link();

 private:
  gl_program& _move(gl_program& other);

  uint32_t _id = 0;
};

class gl_program_guard final {
 public:
  gl_program_guard(gl_program const& p);
  ~gl_program_guard();
};

} // namespace aether