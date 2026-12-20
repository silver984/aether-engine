/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "../int.h"
#include "../math/vec2.h"
#include "../math/vec4.h"

#include <span>

namespace aeth {

struct glvtx {
  vec2<> pos;
  vec2<> texuv;
  vec4<> color;
};

class glvtxbuf final {
 public:
  glvtxbuf()                = default;
  glvtxbuf(glvtxbuf const&) = delete;
  glvtxbuf(glvtxbuf&&);

  ~glvtxbuf();

  glvtxbuf& operator=(glvtxbuf const&) = delete;
  glvtxbuf& operator=(glvtxbuf&&);

  static glvtxbuf gen();

  void upload(std::span<glvtx> vtxs);
  void release();

 private:
  glvtxbuf& _mov(glvtxbuf& o);

  u32 _id{};

  friend class glvtxbuf_bindgrd;
};

class glvtxbuf_bindgrd final {
 public:
  glvtxbuf_bindgrd(glvtxbuf& o);
  ~glvtxbuf_bindgrd();

 private:
  int _prev{};
};

class glvtxarr final {
 public:
  glvtxarr()                = default;
  glvtxarr(glvtxarr const&) = delete;
  glvtxarr(glvtxarr&& o);

  ~glvtxarr();

  glvtxarr& operator=(glvtxarr const&) = delete;
  glvtxarr& operator=(glvtxarr&& o);

  static glvtxarr gen();

  void release();

 private:
  glvtxarr& _mov(glvtxarr& o);

  u32 _id{};

  friend class glvtxarr_bindgrd;
};

class glvtxarr_bindgrd final {
 public:
  glvtxarr_bindgrd(glvtxarr const& o);
  ~glvtxarr_bindgrd();

 private:
  int _prev{};
};

} /* namespace aeth */