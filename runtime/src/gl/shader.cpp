/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "shader.h"
#include "../assert.h"

#include <glad/glad.h>

#include <utility>

namespace aeth {

glshader::glshader(glshader&& o) {
  _mov(o);
}

glshader::~glshader() {
  release();
}

glshader& glshader::operator=(glshader&& o) {
  return _mov(o);
}

glshader glshader::create(u32 type) {
  glshader o;
  o._id = glCreateShader(type);
  return o;
}

void glshader::set(std::string_view s) {
  AETH_ASSERT(_id != 0);
  char const* cstr = s.data();
  int const   len  = static_cast<int>(s.size());
  glShaderSource(_id, 1, &cstr, &len);
}

bool glshader::compile() {
  AETH_ASSERT(_id != 0);
  glCompileShader(_id);
  int res{};
  glGetShaderiv(_id, GL_COMPILE_STATUS, &res);
  return res == GL_TRUE;
}

void glshader::release() {
  if (_id == 0)
    return;
  glDeleteShader(_id);
  _id = 0;
}

glshader& glshader::_mov(glshader& o) {
  if (this == &o)
    return *this;
  release();
  _id = std::exchange(o._id, 0);
  return *this;
}

} /* namespace aether */