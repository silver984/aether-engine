/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_MAT3_HPP__
#define __AETHER_MAT3_HPP__

#include "primtypes.hpp"
#include "vectypes.hpp"

#include <cmath>
#include <ranges>
#include <utility>

namespace aether {

class mat3 final {
 public:
  constexpr mat3() {}

  template <typename Self>
  constexpr decltype(auto) operator[](this Self&& s, u64 row, u64 col) {
    return std::forward_like<Self>(s._m[(row * 3) + col]);
  }

  constexpr static mat3 iden() {
    mat3 o;
    o[0, 0] = 1.f;
    o[1, 1] = 1.f;
    o[2, 2] = 1.f;
    return o;
  }

  static mat3 rotrad(f32 v) {
    f32 const c = std::cos(v);
    f32 const s = std::sin(v);
    mat3      o = iden();
    o[0, 0]     = c;
    o[0, 1]     = -s;
    o[1, 0]     = s;
    o[1, 1]     = c;
    return o;
  }

  static mat3 skewrad(vec2f32 v) {
    vec2f32 const t(std::tan(v[0]), std::tan(v[1]));
    mat3          o = iden();
    o[0, 1]         = t[0];
    o[1, 0]         = t[1];
    return o;
  }

  constexpr static mat3 translate(vec2f32 v) {
    mat3 o  = iden();
    o[0, 2] = v[0];
    o[1, 2] = v[1];
    return o;
  }

  constexpr static mat3 scale(vec2f32 v) {
    mat3 o  = iden();
    o[0, 0] = v[0];
    o[1, 1] = v[1];
    return o;
  }

  constexpr static mat3 orthoproj(vec2f32 v) {
    mat3 o  = iden();
    o[0, 0] = 2.f / v[0];
    o[1, 1] = -2.f / v[1];
    o[0, 2] = -1.f;
    o[1, 2] = 1.f;
    o[2, 2] = 1.f;
    return o;
  }

  constexpr vec2f32 transform(vec2f32 v) const {
    return vec2f32(v[0] * (*this)[0, 0] + v[1] * (*this)[0, 1] + (*this)[0, 2],
                   v[0] * (*this)[1, 0] + v[1] * (*this)[1, 1] + (*this)[1, 2]);
  }

  constexpr vec2f32 translate() const {
    return vec2f32((*this)[0, 2], (*this)[1, 2]);
  }

  constexpr f32* data() {
    return _m;
  }

  constexpr f32 const* data() const {
    return _m;
  }

  constexpr mat3 operator*(mat3 const& m) const {
    mat3           o;
    constexpr auto range = std::views::iota(0, 3);
    for (size_t row : range) {
      for (size_t col : range) {
        f32 sum{};
        for (size_t i : range)
          sum += (*this)[row, i] * m[i, col];
        o[row, col] = sum;
      }
    }
    return o;
  }

 private:
  f32 _m[9]{};
};

}

#endif