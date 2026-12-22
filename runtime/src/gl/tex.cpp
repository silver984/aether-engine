/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "tex.h"
#include "../assert.h"

#include <glad/glad.h>

#include <utility>

namespace aeth {

gltex::gltex(gltex&& o) {
  _mov(o);
}

gltex::~gltex() {
  release();
}

gltex& gltex::operator=(gltex&& o) {
  return _mov(o);
}

gltex gltex::gen() {
  gltex o;
  glGenTextures(1, &o._id);
  return o;
}

void gltex::spec(u8* data, vec2i bounds, u32 internalfmt, u32 fmt) {
  AETH_ASSERT(_curbound() == _id);
  glTexImage2D(GL_TEXTURE_2D, 0, internalfmt, bounds[0], bounds[1], 0, fmt, GL_UNSIGNED_BYTE, (void*) data);
  setfilter(GL_NEAREST);
}

void gltex::setfilter(u32 f) {
  AETH_ASSERT(_curbound() == _id);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, f);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, f);
}

void gltex::bind(u32 unit) {
  AETH_ASSERT(_id != 0);
  u32 const cur = _curbound();
  if (cur == _id)
    return;
  _prevbound = cur;
  glActiveTexture(GL_TEXTURE0 + unit);
  glBindTexture(GL_TEXTURE_2D, _id);
}

void gltex::unbind() {
  AETH_ASSERT(_curbound() == _id);
  glBindTexture(GL_TEXTURE_2D, _prevbound);
}

void gltex::release() {
  if (_id == 0)
    return;
  glDeleteTextures(1, &_id);
  _id = 0;
}

gltex& gltex::_mov(gltex& o) {
  if (this == &o)
    return *this;
  release();
  _id = std::exchange(o._id, 0);
  return *this;
}

u32 gltex::_curbound() const {
  int o{};
  glGetIntegerv(GL_TEXTURE_BINDING_2D, &o);
  AETH_ASSERT(o >= 0);
  return (u32) o;
}

} /* namespace aeth */