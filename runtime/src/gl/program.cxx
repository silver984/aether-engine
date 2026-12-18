// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include "program.h"

#include <glad/glad.h>

#include <utility>

namespace aether {

gl_program::gl_program(gl_program&& other) {
  _move(other);
}

gl_program& gl_program::operator=(gl_program&& other) {
  return _move(other);
}

gl_program::~gl_program() {
  release();
}

gl_program gl_program::create() {
  gl_program out;
  out._id = glCreateProgram();
  return out;
}

void gl_program::release() {
  glDeleteProgram(_id);
}

void gl_program::attach_shader(gl_shader const& s) {
  glAttachShader(_id, s._id);
}

void gl_program::detach_shader(gl_shader const& s) {
  glDetachShader(_id, s._id);
}

bool gl_program::link() {
  glLinkProgram(_id);

  int res;
  glGetProgramiv(_id, GL_LINK_STATUS, &res);

  if (res != GL_TRUE) return false;
  return true;
}

gl_program& gl_program::_move(gl_program& other) {
  release();
  _id = std::exchange(other._id, 0);
  return *this;
}

gl_program_guard::gl_program_guard(gl_program const& p) {
  glUseProgram(p._id);
}

gl_program_guard::~gl_program_guard() {
  glUseProgram(0);
}

} // namespace aether