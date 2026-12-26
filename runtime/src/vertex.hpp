/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_VERTEX_HPP__
#define __AETHER_VERTEX_HPP__

#include "int.hpp"
#include "vectypes.hpp"

#include <span>

namespace aether {

struct vertex {
  vec2f pos;
  vec2f texuv;
  vec4f color;
};

class vertexbuf final {
 public:
  vertexbuf() {}
  vertexbuf(vertexbuf const&) = delete;
  vertexbuf(vertexbuf&&);

  ~vertexbuf();

  vertexbuf& operator=(vertexbuf const&) = delete;
  vertexbuf& operator=(vertexbuf&&);

  static vertexbuf gen();

  void upload(std::span<vertex const> vtxs);

  void bind();
  void unbind();

  void release();

 private:
  vertexbuf& _mov(vertexbuf& o);

  u32 _curbound() const;

  u32 _id{};
  u32 _prevbound{};
};

class vertexarr final {
 public:
  vertexarr() {}
  vertexarr(vertexarr const&) = delete;
  vertexarr(vertexarr&& o);

  ~vertexarr();

  vertexarr& operator=(vertexarr const&) = delete;
  vertexarr& operator=(vertexarr&& o);

  static vertexarr gen();

  void bind();
  void unbind();
  void release();

 private:
  vertexarr& _mov(vertexarr& o);

  u32 _curbound() const;

  u32 _id{};
  u32 _prevbound{};
};

}

#endif