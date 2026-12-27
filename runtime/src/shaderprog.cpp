/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "shaderprog.hpp"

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

bool shaderprog::attach(shader const& s) {
  if (!valid() || !s.valid())
    return false;
  glAttachShader(_id, s._id);
  return true;
}

bool shaderprog::detach(shader const& s) {
  if (!valid() || !s.valid())
    return false;
  glDetachShader(_id, s._id);
  return true;
}

bool shaderprog::use() {
  if (!valid())
    return false;
  u32 const cur = _cur();
  if (cur == _id)
    return true;
  _prevuse = cur;
  glUseProgram(_id);
  return true;
}

bool shaderprog::cease() {
  if (!valid() || _cur() != _id)
    return false;
  glUseProgram(_prevuse);
  return true;
}

bool shaderprog::link() {
  if (!valid())
    return false;
  glLinkProgram(_id);
  i32 res{};
  glGetProgramiv(_id, GL_LINK_STATUS, &res);
  return res == GL_TRUE;
}

bool shaderprog::release() {
  if (_id == 0)
    return false;
  glDeleteProgram(_id);
  _id = 0;
  return true;
}

shaderprog& shaderprog::_mov(shaderprog& o) {
  if (this == &o)
    return *this;
  release();
  _id = std::exchange(o._id, 0);
  return *this;
}

u32 shaderprog::_cur() const {
  i32 o{};
  glGetIntegerv(GL_CURRENT_PROGRAM, &o);
  return (u32) o;
}

}
