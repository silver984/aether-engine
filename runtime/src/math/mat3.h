/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "vec2.h"

#include <cmath>
#include <ranges>
#include <utility>

namespace aeth {

class mat3 final {
 public:
  constexpr mat3() = default;

  template <typename Self>
  constexpr decltype(auto) operator[](this Self&& s, size_t row, size_t col) {
    return std::forward_like<Self>(s._m[row * 3 + col]);
  }

  constexpr static mat3 iden() {
    mat3 o;
    o[0, 0] = 1.f;
    o[1, 1] = 1.f;
    o[2, 2] = 1.f;
    return o;
  }

  static mat3 rotrad(float v) {
    float const c = std::cos(v);
    float const s = std::sin(v);
    mat3        o;
    o[0, 0] = c;
    o[0, 1] = -s;
    o[1, 0] = s;
    o[1, 1] = c;
    return o;
  }

  static mat3 skewrad(vec2<> v) {
    vec2<> const t(std::tan(v.x), std::tan(v.y));
    mat3         o;
    o[0, 1] = t.x;
    o[1, 0] = t.y;
    return o;
  }

  constexpr static mat3 translate(vec2<> v) {
    mat3 o;
    o[0, 2] = v.x;
    o[1, 2] = v.y;
    return o;
  }

  constexpr static mat3 scale(vec2<> v) {
    mat3 o;
    o[0, 0] = v.x;
    o[1, 1] = v.y;
    return o;
  }

  constexpr static mat3 orthoproj(vec2<> v) {
    mat3 o;
    o[0, 0] = 2.f / v.x;
    o[1, 1] = -2.f / v.y;
    o[0, 2] = -1.f;
    o[1, 2] = 1.f;
    o[2, 2] = 1.f;
    return o;
  }

  constexpr vec2<> transform(vec2<> v) const {
    return vec2<>(v.x * (*this)[0, 0] + v.y * (*this)[0, 1] + (*this)[0, 2], v.x * (*this)[1, 0] + v.y * (*this)[1, 1] + (*this)[1, 2]);
  }

  constexpr vec2<> translate() const {
    return vec2<>((*this)[0, 2], (*this)[1, 2]);
  }

  constexpr float* data() {
    return _m;
  }

  constexpr float const* data() const {
    return _m;
  }

  constexpr mat3 operator*(mat3 const& m) const {
    mat3           o;
    constexpr auto range = std::views::iota(0, 3);
    for (size_t row : range) {
      for (size_t col : range) {
        float sum{};
        for (size_t i : range)
          sum += (*this)[row, i] * m[i, col];
        o[row, col] = sum;
      }
    }
    return o;
  }

 private:
  float _m[9]{};
};

} /* namespace aether */