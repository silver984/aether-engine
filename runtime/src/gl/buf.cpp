/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "buf.h"
#include "../assert.h"

#include <glad/glad.h>

#include <utility>

namespace aeth {

glbuf::glbuf(glbuf&& o) {
  _mov(o);
}

glbuf& glbuf::operator=(glbuf&& o) {
  return _mov(o);
}

glbuf::~glbuf() {
  release();
}

glbuf glbuf::gen() {
  glbuf ret;
  glGenBuffers(1, &ret._id);
  return ret;
}

void glbuf::bind(glbuftar tar) {
  AETH_ASSERTMSG(this->_id != 0, "Attempted to bind invalid glbuf.");
  glBindBuffer(std::to_underlying(tar), _id);
  _tar = tar;
}

void glbuf::bufdat(glbufusage usage) {
  AETH_ASSERTMSG(this->_id != 0, "Attempted to create and initialize data store for invalid glbuf.");
  glBufferData(_id, _pos.capacity + _texuv.capacity + _color.capacity, &_pos, std::to_underlying(usage));
}

void glbuf::release() {
  glDeleteBuffers(1, &_id);
}

glbuf& glbuf::_mov(glbuf& o) {
  release();
  _id = std::exchange(o._id, 0);
  return *this;
}

}