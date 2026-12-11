// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_ENGINE_MATH_VEC4_H__
#define __AETHER_ENGINE_MATH_VEC4_H__

#include <aether/engine/math/vecx.h>

namespace aether {

template <typename val_t = float>
struct vec4 : public vecx<vec4, val_t, 4> {
  constexpr vec4() = default;

  constexpr vec4(val_t v)
    : w(v)
    , x(v)
    , y(v)
    , z(v) {}

  constexpr vec4(val_t wv, val_t xv, val_t yv, val_t zv)
    : w(wv)
    , x(xv)
    , y(yv)
    , z(zv) {}

  template <typename self_t>
  constexpr decltype(auto) operator[](this self_t&& self, std::size_t i) {
    switch (i) {
    case 0: {
      return std::forward_like<self_t>(self.w);
    }
    case 1: {
      return std::forward_like<self_t>(self.x);
    }
    case 2: {
      return std::forward_like<self_t>(self.y);
    }
    default: {
      return std::forward_like<self_t>(self.z);
    }
    }
  }

  val_t w{};
  val_t x{};
  val_t y{};
  val_t z{};
};

} // namespace aether

#endif // __AETHER_ENGINE_MATH_VEC4_H__