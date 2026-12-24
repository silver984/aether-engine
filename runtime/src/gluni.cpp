/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "gluni.hpp"

#include <glad/glad.h>

namespace aether {

gluni gluni::from(glprog const& p, std::string_view s) {
  gluni o;
  o._loc = glGetUniformLocation(p._id, s.data());
  return o;
}

void gluni::mat3fv(mat3 const& o) {
  glUniformMatrix3fv(_loc, 1, GL_TRUE, o.data());
}

void gluni::uni4f(vec4f o) {
  glUniform4f(_loc, o[0], o[1], o[2], o[3]);
}

void gluni::uni1i(int o) {
  glUniform1i(_loc, o);
}

}