/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "prog.h"
#include "../assert.h"

#include <glad/glad.h>

#include <utility>

namespace aeth {

glprog::glprog(glprog&& o) {
  _mov(o);
}

glprog::~glprog() {
  release();
}

glprog& glprog::operator=(glprog&& o) {
  return _mov(o);
}

glprog glprog::create() {
  glprog o;
  o._id = glCreateProgram();
  return o;
}

void glprog::attach(glshader const& s) {
  AETH_ASSERT(_id != 0);
  AETH_ASSERT(s._id != 0);
  glAttachShader(_id, s._id);
}

void glprog::detach(glshader const& s) {
  AETH_ASSERT(_id != 0);
  AETH_ASSERT(s._id != 0);
  glDetachShader(_id, s._id);
}

bool glprog::link() {
  AETH_ASSERT(_id != 0);
  glLinkProgram(_id);
  int res{};
  glGetProgramiv(_id, GL_LINK_STATUS, &res);
  return res == GL_TRUE;
}

void glprog::release() {
  if (_id == 0)
    return;
  glDeleteProgram(_id);
  _id = 0;
}

glprog& glprog::_mov(glprog& o) {
  if (this == &o)
    return *this;
  release();
  _id = std::exchange(o._id, 0);
  return *this;
}

glprog_usegrd::glprog_usegrd(glprog const& p) {
  AETH_ASSERT(p._id != 0);
  glGetIntegerv(GL_CURRENT_PROGRAM, &_prev);
  glUseProgram(p._id);
}

glprog_usegrd::~glprog_usegrd() {
  glUseProgram(_prev);
}

} /* namespace aether */
