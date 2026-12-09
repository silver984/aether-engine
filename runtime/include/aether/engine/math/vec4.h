// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_ENGINE_MATH_VEC4_H_
#define AETHER_ENGINE_MATH_VEC4_H_

#include <aether/engine/math/vecx.h>

namespace aether {

template <typename val_t>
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
    decltype(auto) ret_self = std::forward_like<self_t>(self);

    switch (i) {
    case 0: {
      return ret_self.w;
    }
    case 1: {
      return ret_self.x;
    }
    case 2: {
      return ret_self.y;
    }
    default: {
      return ret_self.z;
    }
    }
  }

  val_t w = val_t{};
  val_t x = val_t{};
  val_t y = val_t{};
  val_t z = val_t{};
};

} // namespace aether

#endif // AETHER_ENGINE_MATH_VEC4_H_