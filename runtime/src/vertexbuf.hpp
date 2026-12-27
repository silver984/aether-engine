/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_VERTEXBUF_HPP__
#define __AETHER_VERTEXBUF_HPP__

#include "primtypes.hpp"

namespace aether {

class vertexbuf final {
 public:
  vertexbuf() {}
  vertexbuf(vertexbuf const&) = delete;
  vertexbuf(vertexbuf&&);

  ~vertexbuf();

  vertexbuf& operator=(vertexbuf const&) = delete;
  vertexbuf& operator=(vertexbuf&&);

  static vertexbuf gen();

  void bind();
  void unbind();
  void release();

 private:
  vertexbuf& _mov(vertexbuf& o);
  u32        _curbound() const;

  u32 _id{};
  u32 _prevbound{};
};

}

#endif