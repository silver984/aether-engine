/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "uniform.hpp"

#include <glad/glad.h>

namespace aether {

uniform uniform::from(shaderprog const& p, std::string_view s) {
  uniform o;
  o._loc = glGetUniformLocation(p._id, s.data());
  return o;
}

void uniform::mat3fv(mat3 const& o) {
  glUniformMatrix3fv(_loc, 1, GL_TRUE, o.data());
}

void uniform::uni4f(vec4f32 o) {
  glUniform4f(_loc, o[0], o[1], o[2], o[3]);
}

void uniform::uni1i(i32 o) {
  glUniform1i(_loc, o);
}

}