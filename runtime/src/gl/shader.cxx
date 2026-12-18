// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include "shader.h"

#include <glad/glad.h>

#include <utility>

namespace aether {

gl_shader::gl_shader(gl_shader&& other) {
  _move(other);
}

gl_shader& gl_shader::operator=(gl_shader&& other) {
  return _move(other);
}

gl_shader::~gl_shader() {
  release();
}

gl_shader gl_shader::create(int type) {
  gl_shader out;
  out._id = glCreateShader(type);
  return out;
}

void gl_shader::release() {
  glDeleteShader(_id);
}

void gl_shader::set_source(std::string_view src) {
  char const* src_c_str = src.data();
  glShaderSource(_id, 1, &src_c_str, nullptr);
}

bool gl_shader::compile() {
  glCompileShader(_id);

  int res;
  glGetShaderiv(_id, GL_COMPILE_STATUS, &res);

  if (res != GL_TRUE) return false;
  return true;
}

gl_shader& gl_shader::_move(gl_shader& other) {
  release();
  _id = std::exchange(other._id, 0);
  return *this;
}

} // namespace aether