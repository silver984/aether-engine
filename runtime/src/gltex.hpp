/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_GLTEX_HPP__
#define __AETHER_GLTEX_HPP__

#include "int.hpp"
#include "vectypes.hpp"

#include <glad/glad.h>

namespace aether {

class gltex final {
 public:
  gltex()             = default;
  gltex(gltex const&) = delete;
  gltex(gltex&& o);

  ~gltex();

  gltex& operator=(gltex const&) = delete;
  gltex& operator=(gltex&& o);

  static gltex gen();

  void spec(u8* data, vec2i bounds, u32 internalfmt, u32 fmt);

  void setfilter(u32 f);

  void bind(u32 unit);
  void unbind();

  void release();

 private:
  gltex& _mov(gltex& o);

  u32 _curbound() const;

  u32 _id{};
  u32 _prevbound{};
};

}

#endif