/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "vec.h"

#include <type_traits>

namespace aeth {

template <typename T = float>
  requires std::is_arithmetic_v<T>
struct vec4 : vec<vec4, T, 4> {
  constexpr vec4() = default;

  constexpr vec4(T v)
    : w(v)
    , x(v)
    , y(v)
    , z(v) {}

  constexpr vec4(T wv, T xv, T yv, T zv)
    : w(wv)
    , x(xv)
    , y(yv)
    , z(zv) {}

  template <typename Self>
  constexpr decltype(auto) operator[](this Self&& self, size_t i) {
    switch (i) {
    case 0:  return std::forward_like<Self>(self.w);
    case 1:  return std::forward_like<Self>(self.x);
    case 2:  return std::forward_like<Self>(self.y);
    default: return std::forward_like<Self>(self.z);
    }
  }

  T w{};
  T x{};
  T y{};
  T z{};
};

} /* namespace aether */