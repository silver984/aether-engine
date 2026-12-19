/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "shader.h"
#include "../assert.h"

#include <utility>

namespace aeth {

glshader::glshader(glshader&& o) {
  _mov(o);
}

glshader& glshader::operator=(glshader&& o) {
  return _mov(o);
}

glshader::~glshader() {
  release();
}

glshader glshader::create(glshadertype t) {
  glshader o;
  o._id = glCreateShader(std::to_underlying(t));
  return o;
}

void glshader::release() {
  glDeleteShader(_id);
}

void glshader::src(std::string_view s) {
  AETH_ASSERTMSG(this->_id != 0, "Attempted to replace source code for invalid `glshader`.");
  char const* cstr = s.data();
  int const   len  = static_cast<int>(s.size());
  glShaderSource(_id, 1, &cstr, &len);
}

bool glshader::compile() {
  AETH_ASSERTMSG(this->_id != 0, "Attempted to compile invalid `glshader`.");
  glCompileShader(_id);
  int res{};
  glGetShaderiv(_id, GL_COMPILE_STATUS, &res);
  return res == GL_TRUE;
}

glshader& glshader::_mov(glshader& o) {
  release();
  _id = std::exchange(o._id, 0);
  return *this;
}

} /* namespace aether */