/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "vertexarr.hpp"

#include <glad/glad.h>

#include <utility>

namespace aether {

vertexarr::vertexarr(vertexarr&& o) {
  _mov(o);
}

vertexarr::~vertexarr() {
  release();
}

vertexarr& vertexarr::operator=(vertexarr&& o) {
  return _mov(o);
}

vertexarr vertexarr::gen() {
  vertexarr o;
  glGenVertexArrays(1, &o._id);
  return o;
}

bool vertexarr::select() {
  if (!valid())
    return false;
  u32 const cur = _curbound();
  if (cur == _id)
    return true;
  _prevbound = cur;
  glBindVertexArray(_id);
  return true;
}

bool vertexarr::deselect() {
  if (!valid())
    return false;
  u32 const cur = _curbound();
  if (cur != _id)
    return false;
  glBindVertexArray(_prevbound);
  return true;
}

bool vertexarr::supply(std::span<vertex const> o) {
  if (o.empty() || !select())
    return false;
  u32 vbo{};
  glGenBuffers(1, &vbo);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, o.size_bytes(), (void*) o.data(), GL_STATIC_DRAW);
  deselect();
  glDeleteBuffers(1, &vbo);
  return true;
}

bool vertexarr::release() {
  if (!valid())
    return false;
  glDeleteVertexArrays(1, &_id);
  _id = 0;
  return true;
}

vertexarr& vertexarr::_mov(vertexarr& o) {
  if (this == &o)
    return *this;
  release();
  _id = std::exchange(o._id, 0);
  return *this;
}

u32 vertexarr::_curbound() const {
  i32 o{};
  glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &o);
  return (u32) o;
}

}