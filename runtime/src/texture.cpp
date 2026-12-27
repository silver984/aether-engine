/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "texture.hpp"
#include "assert.hpp"

#include <glad/glad.h>

#include <utility>

namespace aether {

texture::texture(texture&& o) {
  _mov(o);
}

texture::~texture() {
  release();
}

texture& texture::operator=(texture&& o) {
  return _mov(o);
}

texture texture::gen() {
  texture o;
  glGenTextures(1, &o._id);
  return o;
}

void texture::spec(u8* data, vec2i32 bounds, u32 internalfmt, u32 fmt) {
  AETHER_ASSERT(_curbound() == _id);
  glTexImage2D(GL_TEXTURE_2D, 0, internalfmt, bounds[0], bounds[1], 0, fmt, GL_UNSIGNED_BYTE, (void*) data);
  setfilter(GL_NEAREST);
}

void texture::setfilter(u32 f) {
  AETHER_ASSERT(_curbound() == _id);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, f);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, f);
}

void texture::bind(u32 unit) {
  AETHER_ASSERT(_id != 0);
  u32 const cur = _curbound();
  if (cur == _id)
    return;
  _prevbound = cur;
  glActiveTexture(GL_TEXTURE0 + unit);
  glBindTexture(GL_TEXTURE_2D, _id);
}

void texture::unbind() {
  AETHER_ASSERT(_curbound() == _id);
  glBindTexture(GL_TEXTURE_2D, _prevbound);
}

void texture::release() {
  if (_id == 0)
    return;
  glDeleteTextures(1, &_id);
  _id = 0;
}

texture& texture::_mov(texture& o) {
  if (this == &o)
    return *this;
  release();
  _id = std::exchange(o._id, 0);
  return *this;
}

u32 texture::_curbound() const {
  int o{};
  glGetIntegerv(GL_TEXTURE_BINDING_2D, &o);
  AETHER_ASSERT(o >= 0);
  return (u32) o;
}

}