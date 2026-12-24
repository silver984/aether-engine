/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_GLVTX_HPP__
#define __AETHER_GLVTX_HPP__

#include "int.hpp"
#include "vectypes.hpp"

#include <span>

namespace aether {

struct glvtx {
  vec2f pos;
  vec2f texuv;
  vec4f color;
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

  void upload(std::span<glvtx const> vtxs);

  void bind();
  void unbind();

  void release();

 private:
  glvtxbuf& _mov(glvtxbuf& o);

  u32 _curbound() const;

  u32 _id{};
  u32 _prevbound{};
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

  void bind();
  void unbind();
  void release();

 private:
  glvtxarr& _mov(glvtxarr& o);

  u32 _curbound() const;

  u32 _id{};
  u32 _prevbound{};
};

}

#endif