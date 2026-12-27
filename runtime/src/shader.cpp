/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "shader.hpp"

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

bool shader::set(std::string_view s) {
  if (!valid())
    return false;
  char const* cstr = s.data();
  i32 const   len  = (i32) s.size();
  glShaderSource(_id, 1, &cstr, &len);
  return true;
}

bool shader::compile() {
  if (!valid())
    return false;
  glCompileShader(_id);
  i32 o{};
  glGetShaderiv(_id, GL_COMPILE_STATUS, &o);
  return o == GL_TRUE;
}

bool shader::release() {
  if (!valid())
    return false;
  glDeleteShader(_id);
  _id = 0;
  return true;
}

shader& shader::_mov(shader& o) {
  if (this == &o)
    return *this;
  release();
  _id = std::exchange(o._id, 0);
  return *this;
}

}