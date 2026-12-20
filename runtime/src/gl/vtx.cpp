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

void glvtxbuf::upload(std::span<glvtx> vtxs) {
  int curbound{};
  glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &curbound);
  if (curbound != _id)
    return;
  glBufferData(GL_ARRAY_BUFFER, vtxs.size_bytes(), vtxs.data(), GL_STATIC_DRAW);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(glvtx), reinterpret_cast<void*>(offsetof(glvtx, pos)));
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(glvtx), reinterpret_cast<void*>(offsetof(glvtx, texuv)));
  glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(glvtx), reinterpret_cast<void*>(offsetof(glvtx, color)));
  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
  glEnableVertexAttribArray(2);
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

glvtxbuf_bindgrd::glvtxbuf_bindgrd(glvtxbuf& o) {
  AETH_ASSERT(o._id != 0);
  glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &_prev);
  glBindBuffer(GL_ARRAY_BUFFER, o._id);
}

glvtxbuf_bindgrd::~glvtxbuf_bindgrd() {
  glBindBuffer(GL_ARRAY_BUFFER, _prev);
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

void glvtxarr::release() {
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

glvtxarr_bindgrd::glvtxarr_bindgrd(glvtxarr const& o) {
  AETH_ASSERT(o._id != 0);
  glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &_prev);
  glBindVertexArray(o._id);
}

glvtxarr_bindgrd::~glvtxarr_bindgrd() {
  glBindVertexArray(_prev);
}

} /* namespace aeth */
