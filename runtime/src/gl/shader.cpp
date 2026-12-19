/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "shader.h"

#include <glad/glad.h>

#include <utility>

namespace aeth {

glshader::glshader(glshader&& other) {
  _move(other);
}

glshader& glshader::operator=(glshader&& other) {
  return _move(other);
}

glshader::~glshader() {
  release();
}

glshader glshader::create(int type) {
  glshader out;
  out._id = glCreateShader(type);
  return out;
}

void glshader::release() {
  glDeleteShader(_id);
}

void glshader::setsource(std::string_view src) {
  char const* cstr = src.data();
  glShaderSource(_id, 1, &cstr, nullptr);
}

bool glshader::compile() {
  glCompileShader(_id);
  int res;
  glGetShaderiv(_id, GL_COMPILE_STATUS, &res);
  if (res != GL_TRUE)
    return false;
  return true;
}

glshader& glshader::_move(glshader& other) {
  release();
  _id = std::exchange(other._id, 0);
  return *this;
}

} /* namespace aether */