/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "shaderprog.hpp"
#include "assert.hpp"

#include <glad/glad.h>

#include <utility>

namespace aether {

shaderprog::shaderprog(shaderprog&& o) {
  _mov(o);
}

shaderprog::~shaderprog() {
  release();
}

shaderprog& shaderprog::operator=(shaderprog&& o) {
  return _mov(o);
}

shaderprog shaderprog::create() {
  shaderprog o;
  o._id = glCreateProgram();
  return o;
}

void shaderprog::attach(shader const& s) {
  AETHER_ASSERT(_id != 0);
  AETHER_ASSERT(s._id != 0);
  glAttachShader(_id, s._id);
}

void shaderprog::detach(shader const& s) {
  AETHER_ASSERT(_id != 0);
  AETHER_ASSERT(s._id != 0);
  glDetachShader(_id, s._id);
}

void shaderprog::use() {
  AETHER_ASSERT(_id != 0);
  u32 const cur = _curuse();
  if (cur == _id)
    return;
  _prevuse = cur;
  glUseProgram(_id);
}

void shaderprog::unuse() {
  AETHER_ASSERT(_curuse() == _id);
  glUseProgram(_prevuse);
}

bool shaderprog::link() {
  AETHER_ASSERT(_id != 0);
  glLinkProgram(_id);
  int res{};
  glGetProgramiv(_id, GL_LINK_STATUS, &res);
  return res == GL_TRUE;
}

void shaderprog::release() {
  if (_id == 0)
    return;
  glDeleteProgram(_id);
  _id = 0;
}

shaderprog& shaderprog::_mov(shaderprog& o) {
  if (this == &o)
    return *this;
  release();
  _id = std::exchange(o._id, 0);
  return *this;
}

u32 shaderprog::_curuse() const {
  int o{};
  glGetIntegerv(GL_CURRENT_PROGRAM, &o);
  AETHER_ASSERT(o >= 0);
  return (u32) o;
}

}
