/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "prog.h"

#include <glad/glad.h>

#include <utility>

namespace aeth {

glprog::glprog(glprog&& other) {
  _move(other);
}

glprog& glprog::operator=(glprog&& other) {
  return _move(other);
}

glprog::~glprog() {
  release();
}

glprog glprog::create() {
  glprog out;
  out._id = glCreateProgram();
  return out;
}

void glprog::release() {
  glDeleteProgram(_id);
}

void glprog::attachshader(glshader const& s) {
  glAttachShader(_id, s._id);
}

void glprog::detachshader(glshader const& s) {
  glDetachShader(_id, s._id);
}

void glprog::equip() {
  glUseProgram(_id);
}

bool glprog::link() {
  glLinkProgram(_id);

  int res;
  glGetProgramiv(_id, GL_LINK_STATUS, &res);

  if (res != GL_TRUE)
    return false;
  return true;
}

glprog& glprog::_move(glprog& other) {
  release();
  _id = std::exchange(other._id, 0);
  return *this;
}

} /* namespace aether */