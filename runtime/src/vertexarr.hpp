/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_VERTEXARR_HPP__
#define __AETHER_VERTEXARR_HPP__

#include "primtypes.hpp"
#include "vertex.hpp"

#include <span>

namespace aether {

class vertexarr final {
 public:
  vertexarr() {}
  vertexarr(vertexarr const&) = delete;
  vertexarr(vertexarr&& o);

  ~vertexarr();

  vertexarr& operator=(vertexarr const&) = delete;
  vertexarr& operator=(vertexarr&& o);

  static vertexarr gen();

  bool select();
  bool deselect();

  bool supply(std::span<vertex const> o);

  bool release();

  bool valid() const {
    return _id != 0;
  }

  u32 id() const {
    return _id;
  }

 private:
  vertexarr& _mov(vertexarr& o);
  u32        _curbound() const;

  u32 _id{};
  u32 _prevbound{};
};

}

#endif