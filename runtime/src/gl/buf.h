/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "../int.h"
#include "../math/vec2.h"
#include "../math/vec4.h"

#include <glad/glad.h>

namespace aeth {

enum class glbuftar : u32 {
  non                    = 0,
  arrbuf                 = GL_ARRAY_BUFFER,
  cpyrdbuf               = GL_COPY_READ_BUFFER,
  cpywrbuf               = GL_COPY_WRITE_BUFFER,
  elem_arrbuf            = GL_ELEMENT_ARRAY_BUFFER,
  pxpakbuf               = GL_PIXEL_PACK_BUFFER,
  pxunpakbuf             = GL_PIXEL_UNPACK_BUFFER,
  texbuf                 = GL_TEXTURE_BUFFER,
  transform_feedback_buf = GL_TRANSFORM_FEEDBACK_BUFFER,
  ubuf                   = GL_UNIFORM_BUFFER
};

enum class glbufusage : u32 {
  non        = 0,
  streamdraw = GL_STREAM_DRAW,
  streamrd   = GL_STREAM_READ,
  streamcpy  = GL_STREAM_COPY,
  statdraw   = GL_STATIC_DRAW,
  statcpy    = GL_STATIC_COPY,
  dyndraw    = GL_DYNAMIC_DRAW,
  dynrd      = GL_DYNAMIC_READ,
  dyncpy     = GL_DYNAMIC_COPY
};

class glbuf final {
 public:
  glbuf() = default;

  glbuf(glbuf&& o);
  glbuf& operator=(glbuf&& o);

  glbuf(glbuf const&)            = delete;
  glbuf& operator=(glbuf const&) = delete;

  ~glbuf();

  static glbuf gen();

  void bind(glbuftar tar);
  void bufdat(glbufusage usage);
  void release();

 private:
  glbuf& _mov(glbuf& o);

  vec2<> _pos;
  vec2<> _texuv;
  vec4<> _color{1.f};

  glbuftar _tar = glbuftar::non;

  u32 _id = 0;
};

} /* namespace aether */