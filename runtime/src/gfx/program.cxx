// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include "program.h"

#include <glad/glad.h>

namespace aether::gfx {

void program::construct() {
  release();
  _id = glCreateProgram();
}

void program::release() {
  glDeleteProgram(_id);
}

void program::attach_shader(shader const& s) {
  glAttachShader(_id, s._id);
}

void program::detach_shader(shader const& s) {
  glDetachShader(_id, s._id);
}

bool program::link() {
  glLinkProgram(_id);

  int res;
  glGetProgramiv(_id, GL_LINK_STATUS, &res);

  if (res != GL_TRUE) return false;
  return true;
}

program_guard::program_guard(program const& p) {
  glUseProgram(p._id);
}

program_guard::~program_guard() {
  glUseProgram(0);
}

} // namespace aether::gfx