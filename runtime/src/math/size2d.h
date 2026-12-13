// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include "vec2.h"

namespace aether {

template <typename T = float>
  requires std::is_arithmetic_v<T>
struct size2d final : vec<size2d, T, 2> {
  constexpr size2d() = default;

  constexpr size2d(T v)
    : width(v)
    , height(v) {}

  constexpr size2d(T wv, T hv)
    : width(wv)
    , height(hv) {}

  template <typename Self>
  constexpr decltype(auto) operator[](this Self&& self, size_t i) {
    if (i == 0) return std::forward_like<Self>(self.width);
    return std::forward_like<Self>(self.height);
  }

  constexpr vec2<> aspect_ratio() const {
    float const max = std::max(static_cast<float>(width), static_cast<float>(height));
    return vec2<>(width, height) / vec2<>(max);
  }

  T width{};
  T height{};
};

} // namespace aether