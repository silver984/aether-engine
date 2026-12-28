/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "elembuf.hpp"

#include <glad/glad.h>

#include <utility>

namespace aether {

elembuf elembuf::gen() {
  elembuf o;
  glGenBuffers(1, &o._id);
  return o;
}

bool elembuf::upload(std::span<u32 const> idxs, elembufusg usg) {
  if (!bind())
    return false;
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, idxs.size_bytes(), (void*) idxs.data(), std::to_underlying(usg));
  unbind();
  return true;
}

bool elembuf::bind() {
  if (!valid())
    return false;
  u32 const cur = _cur();
  if (cur == _id)
    return true;
  _prev = cur;
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _id);
  return true;
}

bool elembuf::unbind() {
  if (!valid() || _cur() != _id)
    return false;
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _prev);
  return true;
}

bool elembuf::release() {
  if (!valid())
    return false;
  glDeleteBuffers(1, &_id);
  _id = 0;
  return true;
}

u32 elembuf::_cur() {
  i32 o{};
  glGetIntegerv(GL_ELEMENT_ARRAY_BUFFER_BINDING, &o);
  return (u32) o;
}

elembuf& elembuf::_mov(elembuf& o) {
  if (this == &o)
    return *this;
  release();
  _id = std::exchange(o._id, 0);
  return *this;
}

}