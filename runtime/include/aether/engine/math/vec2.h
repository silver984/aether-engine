// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_ENGINE_MATH_VEC2_H_
#define AETHER_ENGINE_MATH_VEC2_H_

#include <type_traits>
#include <utility>

namespace aether {

template <typename T = float>
  requires std::is_arithmetic_v<T>
struct vec2 final {
  constexpr vec2() = default;

  constexpr vec2(T v)
    : x(v)
    , y(v) {}

  constexpr vec2(T xv, T yv)
    : x(xv)
    , y(yv) {}

  template <typename U>
    requires std::is_arithmetic_v<U>
  static constexpr vec2 convert(vec2<U> other) {
    return vec2((U) other.x, (U) other.y);
  }

  template <typename Self>
  constexpr decltype(auto) operator+(this Self&& self) {
    return std::forward_like<Self>(self);
  }

  constexpr vec2 operator-() const { return vec2(-x, -y); }
  constexpr vec2 operator+(vec2 rhs) const { return vec2(x + rhs.x, y + rhs.y); }
  constexpr vec2 operator-(vec2 rhs) const { return vec2(x - rhs.x, y - rhs.y); }
  constexpr vec2 operator*(vec2 rhs) const { return vec2(x * rhs.x, y * rhs.y); }
  constexpr vec2 operator/(vec2 rhs) const { return vec2(x / rhs.x, y / rhs.y); }

  constexpr vec2& operator+=(vec2 rhs) {
    x += rhs.x;
    y += rhs.y;
    return *this;
  }

  constexpr vec2& operator-=(vec2 rhs) {
    x -= rhs.x;
    y -= rhs.y;
    return *this;
  }

  constexpr vec2& operator*=(vec2 rhs) {
    x *= rhs.x;
    y *= rhs.y;
    return *this;
  }

  constexpr vec2& operator/=(vec2 rhs) {
    x /= rhs.x;
    y /= rhs.y;
    return *this;
  }

  constexpr bool operator==(vec2 rhs) const { return x == rhs.x && y == rhs.y; }
  constexpr bool operator!=(vec2 rhs) const { return !((*this) == rhs); }

  T x = T{0};
  T y = T{0};
};

} // namespace aether

#endif // AETHER_MATH_VEC2_H_