// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_VEC2_H_
#define AETHER_VEC2_H_

#include <aether/math/math_array.h>

namespace aether {

template <arithmetic T = float>
struct vec2 final : math_array<vec2, T, 2> {
  constexpr vec2() = default;

  constexpr vec2(T v)
    : x(v)
    , y(v) {}

  constexpr vec2(T xv, T yv)
    : x(xv)
    , y(yv) {}

  template <typename Self>
  constexpr decltype(auto) operator[](this Self&& self, std::size_t i) {
    return i == 0 ? std::forward_like<Self>(self.x) : std::forward_like<Self>(self.y);
  }

  T x = T{0};
  T y = T{0};
};

} // namespace aether

#endif // AETHER_VEC2_H_