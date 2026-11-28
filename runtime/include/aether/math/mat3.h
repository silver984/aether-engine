// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_MATH_MAT3_H_
#define AETHER_MATH_MAT3_H_

#include "vec2.h"

#include <cmath>
#include <ranges>

namespace aether {

class mat3 final {
 public:
  constexpr mat3() = default;

  template <typename Self>
  constexpr decltype(auto) operator[](this Self&& self, std::size_t row, std::size_t col) {
    return std::forward_like<Self>(self.m_[row * 3 + col]);
  }

  [[nodiscard]] static mat3 rotation(float rad) {
    float const c = std::cos(rad);
    float const s = std::sin(rad);
    mat3        out;
    out[0, 0] = c;
    out[0, 1] = -s;
    out[1, 0] = s;
    out[1, 1] = c;
    return out;
  }

  [[nodiscard]] static mat3 skew(vec2<> rad) {
    vec2<> const t(std::tan(rad.x), std::tan(rad.y));
    mat3         out;
    out[0, 1] = t.x;
    out[1, 0] = t.y;
    return out;
  }

  [[nodiscard]] constexpr static mat3 translation(vec2<> val) {
    mat3 out;
    out[0, 2] = val.x;
    out[1, 2] = val.y;
    return out;
  }

  [[nodiscard]] constexpr static mat3 scale(vec2<> val) {
    mat3 out;
    out[0, 0] = val.x;
    out[1, 1] = val.y;
    return out;
  }

  [[nodiscard]] constexpr vec2<> transform_point(vec2<> val) const {
    return vec2<>(val.x * (*this)[0, 0] + val.y * (*this)[0, 1] + (*this)[0, 2],
                  val.x * (*this)[1, 0] + val.y * (*this)[1, 1] + (*this)[1, 2]);
  }

  [[nodiscard]] constexpr vec2<> translation() const {
    return vec2<>((*this)[0, 2], (*this)[1, 2]);
  }

  [[nodiscard]] constexpr mat3 operator()(mat3 const& other) const {
    mat3           out;
    constexpr auto range = std::views::iota(0, 3);

    for (std::size_t row : range) {
      for (std::size_t col : range) {
        float sum{};

        for (std::size_t i : range) {
          sum += (*this)[row, i] * other[i, col];
        }

        out[row, col] = sum;
      }
    }

    return out;
  }

 private:
  float m_[9] = {
    1.f, 0.f, 0.f, //
    0.f, 1.f, 0.f, //
    0.f, 0.f, 1.f,
  };
};

} // namespace aether

#endif // AETHER_MATH_MAT3_H_