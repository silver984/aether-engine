// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include "shader.h"

#include <glad/glad.h>

namespace aether::gfx {

void shader::construct(int type) {
  release();
  _id = glCreateShader(type);
}

void shader::release() {
  glDeleteShader(_id);
}

void shader::set_source(std::string_view src) {
  char const* src_c_str = src.data();
  glShaderSource(_id, 1, &src_c_str, nullptr);
}

bool shader::compile() {
  glCompileShader(_id);

  int res;
  glGetShaderiv(_id, GL_COMPILE_STATUS, &res);

  if (res != GL_TRUE) return false;
  return true;
}

} // namespace aether::gfx