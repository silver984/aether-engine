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

void gltex::spec(u8* data, vec2<size_t> bounds, u32 internalfmt, u32 fmt) {
  if (!_iscurbound())
    return;
  glTexImage2D(GL_TEXTURE_2D, 0, internalfmt, bounds.x, bounds.y, 0, fmt, GL_UNSIGNED_BYTE, reinterpret_cast<void*>(data));
}

void gltex::setfilter(u32 f) {
  if (!_iscurbound())
    return;
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, f);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, f);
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

bool gltex::_iscurbound() const {
  if (_id == 0)
    return false;
  int o{};
  glGetIntegerv(GL_TEXTURE_BINDING_2D, &o);
  return o == _id;
}

gltex_bindgrd::gltex_bindgrd(gltex const& o, u32 unit) {
  AETH_ASSERT(o._id != 0);
  glGetIntegerv(GL_TEXTURE_BINDING_2D, &_prev);
  glActiveTexture(GL_TEXTURE0 + unit);
  glBindTexture(GL_TEXTURE_2D, o._id);
}

gltex_bindgrd::~gltex_bindgrd() {
  glBindTexture(GL_TEXTURE_2D, _prev);
}

} /* namespace aeth */