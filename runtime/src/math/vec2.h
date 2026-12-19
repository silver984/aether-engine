/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "vec.h"

#include <type_traits>

namespace aeth {

template <typename T = float>
  requires std::is_arithmetic_v<T>
struct vec2 final : vec<vec2, T, 2> {
  constexpr vec2() = default;

  constexpr vec2(T v)
    : x(v)
    , y(v) {}

  constexpr vec2(T xv, T yv)
    : x(xv)
    , y(yv) {}

  template <typename Self>
  constexpr decltype(auto) operator[](this Self&& self, size_t i) {
    if (i == 0)
      return std::forward_like<Self>(self.x);
    return std::forward_like<Self>(self.y);
  }

  constexpr float quotient() const {
    return static_cast<float>(x) / static_cast<float>(y);
  }

  T x{};
  T y{};
};

} /* namespace aether */