/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "vtx.h"
#include "../assert.h"

#include <glad/glad.h>

#include <cstddef>
#include <utility>

namespace aeth {

glvtxbuf::glvtxbuf(glvtxbuf&& o) {
  _mov(o);
}

glvtxbuf::~glvtxbuf() {
  release();
}

glvtxbuf& glvtxbuf::operator=(glvtxbuf&& o) {
  return _mov(o);
}

glvtxbuf glvtxbuf::gen() {
  glvtxbuf o;
  glGenBuffers(1, &o._id);
  return o;
}

void glvtxbuf::upload(std::span<glvtx const> vtxs) {
  AETH_ASSERT(_curbound() == _id);
  glBufferData(GL_ARRAY_BUFFER, vtxs.size_bytes(), (void*) vtxs.data(), GL_STATIC_DRAW);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(glvtx), (void*) offsetof(glvtx, pos));
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(glvtx), (void*) offsetof(glvtx, texuv));
  glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(glvtx), (void*) offsetof(glvtx, color));
  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
  glEnableVertexAttribArray(2);
}

void glvtxbuf::bind() {
  AETH_ASSERT(_id != 0);
  u32 const cur = _curbound();
  if (cur == _id)
    return;
  _prevbound = cur;
  glBindBuffer(GL_ARRAY_BUFFER, _id);
}

void glvtxbuf::unbind() {
  AETH_ASSERT(_curbound() == _id);
  glBindBuffer(GL_ARRAY_BUFFER, _prevbound);
}

void glvtxbuf::release() {
  if (_id == 0)
    return;
  glDeleteBuffers(1, &_id);
  _id = 0;
}

glvtxbuf& glvtxbuf::_mov(glvtxbuf& o) {
  if (this == &o)
    return *this;
  release();
  _id = std::exchange(o._id, 0);
  return *this;
}

u32 glvtxbuf::_curbound() const {
  int o{};
  glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &o);
  AETH_ASSERT(o >= 0);
  return (u32) o;
}

glvtxarr::glvtxarr(glvtxarr&& o) {
  _mov(o);
}

glvtxarr::~glvtxarr() {
  release();
}

glvtxarr& glvtxarr::operator=(glvtxarr&& o) {
  return _mov(o);
}

glvtxarr glvtxarr::gen() {
  glvtxarr o;
  glGenVertexArrays(1, &o._id);
  return o;
}

void glvtxarr::bind() {
  u32 const cur = _curbound();
  if (cur == _id)
    return;
  _prevbound = cur;
  glBindVertexArray(_id);
}

void glvtxarr::unbind() {
  AETH_ASSERT(_curbound() == _id);
  glBindVertexArray(_prevbound);
}

void glvtxarr::release() {
  if (_id == 0)
    return;
  glDeleteVertexArrays(1, &_id);
  _id = 0;
}

glvtxarr& glvtxarr::_mov(glvtxarr& o) {
  if (this == &o)
    return *this;
  release();
  _id = std::exchange(o._id, 0);
  return *this;
}

u32 glvtxarr::_curbound() const {
  int o{};
  glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &o);
  AETH_ASSERT(o >= 0);
  return (u32) o;
}

} /* namespace aeth */
