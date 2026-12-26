/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "vertex.hpp"
#include "assert.hpp"

#include <glad/glad.h>

#include <cstddef>
#include <utility>

namespace aether {

vertexbuf::vertexbuf(vertexbuf&& o) {
  _mov(o);
}

vertexbuf::~vertexbuf() {
  release();
}

vertexbuf& vertexbuf::operator=(vertexbuf&& o) {
  return _mov(o);
}

vertexbuf vertexbuf::gen() {
  vertexbuf o;
  glGenBuffers(1, &o._id);
  return o;
}

void vertexbuf::upload(std::span<vertex const> vtxs) {
  AETHER_ASSERT(_curbound() == _id);
  glBufferData(GL_ARRAY_BUFFER, vtxs.size_bytes(), (void*) vtxs.data(), GL_STATIC_DRAW);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(vertex), (void*) offsetof(vertex, pos));
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(vertex), (void*) offsetof(vertex, texuv));
  glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(vertex), (void*) offsetof(vertex, color));
  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
  glEnableVertexAttribArray(2);
}

void vertexbuf::bind() {
  AETHER_ASSERT(_id != 0);
  u32 const cur = _curbound();
  if (cur == _id)
    return;
  _prevbound = cur;
  glBindBuffer(GL_ARRAY_BUFFER, _id);
}

void vertexbuf::unbind() {
  AETHER_ASSERT(_curbound() == _id);
  glBindBuffer(GL_ARRAY_BUFFER, _prevbound);
}

void vertexbuf::release() {
  if (_id == 0)
    return;
  glDeleteBuffers(1, &_id);
  _id = 0;
}

vertexbuf& vertexbuf::_mov(vertexbuf& o) {
  if (this == &o)
    return *this;
  release();
  _id = std::exchange(o._id, 0);
  return *this;
}

u32 vertexbuf::_curbound() const {
  int o{};
  glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &o);
  AETHER_ASSERT(o >= 0);
  return (u32) o;
}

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

void vertexarr::bind() {
  u32 const cur = _curbound();
  if (cur == _id)
    return;
  _prevbound = cur;
  glBindVertexArray(_id);
}

void vertexarr::unbind() {
  AETHER_ASSERT(_curbound() == _id);
  glBindVertexArray(_prevbound);
}

void vertexarr::release() {
  if (_id == 0)
    return;
  glDeleteVertexArrays(1, &_id);
  _id = 0;
}

vertexarr& vertexarr::_mov(vertexarr& o) {
  if (this == &o)
    return *this;
  release();
  _id = std::exchange(o._id, 0);
  return *this;
}

u32 vertexarr::_curbound() const {
  int o{};
  glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &o);
  AETHER_ASSERT(o >= 0);
  return (u32) o;
}

}
