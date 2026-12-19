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

glprog& glprog::operator=(glprog&& o) {
  return _mov(o);
}

glprog::~glprog() {
  release();
}

glprog glprog::create() {
  glprog o;
  o._id = glCreateProgram();
  return o;
}

void glprog::release() {
  glDeleteProgram(_id);
}

void glprog::attachshader(glshader const& s) {
  AETH_ASSERTMSG(this->_id != 0, "Attempted to attach glshader to invalid glprog.");
  AETH_ASSERTMSG(s._id != 0, "Attempted to attach invalid glshader to glprog.");
  glAttachShader(_id, s._id);
}

void glprog::detachshader(glshader const& s) {
  AETH_ASSERTMSG(this->_id != 0, "Attempted to detach glshader from invalid glprog.");
  AETH_ASSERTMSG(s._id != 0, "Attempted to detach invalid glshader from glprog.");
  glDetachShader(_id, s._id);
}

void glprog::equip() {
  glUseProgram(_id);
}

bool glprog::link() {
  AETH_ASSERTMSG(this->_id != 0, "Attempted to link invalid glprog.");
  glLinkProgram(_id);
  int res{};
  glGetProgramiv(_id, GL_LINK_STATUS, &res);
  if (res != GL_TRUE)
    return false;
  return true;
}

glprog& glprog::_mov(glprog& o) {
  release();
  _id = std::exchange(o._id, 0);
  return *this;
}

} /* namespace aether */