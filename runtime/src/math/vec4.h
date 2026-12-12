// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include "vec.h"

#include <type_traits>

namespace aether {

template <typename val_t = float>
  requires std::is_arithmetic_v<val_t>
struct vec4 : public vec<vec4, val_t, 4> {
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
  constexpr decltype(auto) operator[](this self_t&& self, size_t i) {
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