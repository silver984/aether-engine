/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_TEXTURE_HPP__
#define __AETHER_TEXTURE_HPP__

#include "primtypes.hpp"
#include "vectypes.hpp"

#include <glad/glad.h>

namespace aether {

class texture final {
 public:
  texture() {}
  texture(texture const&) = delete;
  texture(texture&& o);

  ~texture();

  texture& operator=(texture const&) = delete;
  texture& operator=(texture&& o);

  static texture gen();

  void spec(u8* data, vec2i32 bounds, u32 internalfmt, u32 fmt);

  void setfilter(u32 f);

  void bind(u32 unit);
  void unbind();

  void release();

 private:
  texture& _mov(texture& o);
  u32      _curbound() const;

  u32 _id{};
  u32 _prevbound{};
};

}

#endif