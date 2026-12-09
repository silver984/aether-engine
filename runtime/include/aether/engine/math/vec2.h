// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_ENGINE_MATH_VEC2_H_
#define AETHER_ENGINE_MATH_VEC2_H_

#include <aether/engine/math/vecx.h>

namespace aether {

template <typename val_t = float>
  requires std::is_arithmetic_v<val_t>
struct vec2 final : public vecx<vec2, val_t, 2> {
  constexpr vec2() = default;

  constexpr vec2(val_t v)
    : x(v)
    , y(v) {}

  constexpr vec2(val_t xv, val_t yv)
    : x(xv)
    , y(yv) {}

  template <typename self_t>
  constexpr decltype(auto) operator[](this self_t&& self, std::size_t i) {
    decltype(auto) ret_self = std::forward_like<self_t>(self);

    if (i == 0) {
      return ret_self.x;
    }

    return ret_self.y;
  }

  val_t x = val_t{};
  val_t y = val_t{};
};

} // namespace aether

#endif // AETHER_MATH_VEC2_H_