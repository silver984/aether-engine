/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "shader.hpp"
#include "assert.hpp"

#include <glad/glad.h>

#include <utility>

namespace aether {

shader::shader(shader&& o) {
  _mov(o);
}

shader::~shader() {
  release();
}

shader& shader::operator=(shader&& o) {
  return _mov(o);
}

shader shader::create(u32 type) {
  shader o;
  o._id = glCreateShader(type);
  return o;
}

void shader::set(std::string_view s) {
  AETHER_ASSERT(_id != 0);
  char const* cstr = s.data();
  int const   len  = (int) s.size();
  glShaderSource(_id, 1, &cstr, &len);
}

bool shader::compile() {
  AETHER_ASSERT(_id != 0);
  glCompileShader(_id);
  int o{};
  glGetShaderiv(_id, GL_COMPILE_STATUS, &o);
  return o == GL_TRUE;
}

void shader::release() {
  if (_id == 0)
    return;
  glDeleteShader(_id);
  _id = 0;
}

shader& shader::_mov(shader& o) {
  if (this == &o)
    return *this;
  release();
  _id = std::exchange(o._id, 0);
  return *this;
}

}