/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_VECTYPES_HPP__
#define __AETHER_VECTYPES_HPP__

#include "int.hpp"
#include "mathops.hpp"

#include <ranges>
#include <type_traits>
#include <utility>

namespace aether {

template <typename T>
concept arithmetic = std::is_arithmetic_v<T>;

template <typename A, typename B>
concept same_capacity_vecs = requires {
  typename A::aether_vec;
  typename B::aether_vec;
  requires(A::cap == B::cap);
};

template <arithmetic T, u64 Cap>
class vec final {
 public:
  using aether_vec = void;
  using type       = T;

  constexpr vec() {}

  template <arithmetic... Args>
    requires(sizeof...(Args) == Cap)
  constexpr vec(Args... args)
    : _v((T) args...) {}

  constexpr vec(T o)
    : _v(o) {}

  template <typename Self>
  constexpr decltype(auto) operator[](this Self&& s, u64 i) {
    return std::forward_like<Self>(s._v[i]);
  }

  template <typename Self>
  constexpr decltype(auto) operator+(this Self&& s) {
    return std::forward_like<Self>(s);
  }

  template <typename Self>
  constexpr auto operator-(this Self const& s) {
    Self o;
    for (u64 i : _range)
      o[i] = -s[i];
    return o;
  }

  template <typename Self, typename Rhs>
    requires(same_capacity_vecs<Self, Rhs>)
  constexpr auto operator+(this Self const& s, Rhs const& r) {
    return s.template _eval<add>(r);
  }

  template <typename Self, typename Rhs>
    requires(same_capacity_vecs<Self, Rhs>)
  constexpr auto operator-(this Self const& s, Rhs const& r) {
    return s.template _eval<subtr>(r);
  }

  template <typename Self, typename Rhs>
    requires(same_capacity_vecs<Self, Rhs>)
  constexpr auto operator*(this Self const& s, Rhs const& r) {
    return s.template _eval<mult>(r);
  }

  template <typename Self, typename Rhs>
    requires(same_capacity_vecs<Self, Rhs>)
  constexpr auto operator/(this Self const& s, Rhs const& r) {
    return s.template _eval<div>(r);
  }

  template <typename Self, typename Rhs>
    requires(same_capacity_vecs<Self, Rhs>)
  constexpr decltype(auto) operator+=(this Self&& s, Rhs const& r) {
    return std::forward_like<Self>(s).template _perf<add_assign>(r);
  }

  template <typename Self, typename Rhs>
    requires(same_capacity_vecs<Self, Rhs>)
  constexpr decltype(auto) operator-=(this Self&& s, Rhs const& r) {
    return std::forward_like<Self>(s).template _perf<subtr_assign>(r);
  }

  template <typename Self, typename Rhs>
    requires(same_capacity_vecs<Self, Rhs>)
  constexpr decltype(auto) operator*=(this Self&& s, Rhs const& r) {
    return std::forward_like<Self>(s).template _perf<mult_assign>(r);
  }

  template <typename Self, typename Rhs>
    requires(same_capacity_vecs<Self, Rhs>)
  constexpr decltype(auto) operator/=(this Self&& s, Rhs const& r) {
    return std::forward_like<Self>(s).template _perf<div_assign>(r);
  }

  template <typename Self, typename Rhs>
    requires(same_capacity_vecs<Self, Rhs>)
  constexpr bool operator==(this Self const& s, Rhs const& r) {
    for (u64 i : _range) {
      if (s[i] != r[i])
        return false;
    }
    return true;
  }

  template <typename Self, typename Rhs>
    requires(same_capacity_vecs<Self, Rhs>)
  constexpr bool operator!=(this Self const& s, Rhs const& r) {
    return !(s == r);
  }

  template <typename Self, typename Other>
    requires(same_capacity_vecs<Self, Other>)
  constexpr operator Other(this Self const& s) {
    Other o;
    for (u64 i : _range)
      o[i] = (typename Other::type) s[i];
    return o;
  }

  static constexpr u64 cap = Cap;

 private:
  template <typename Op, typename Self, typename Rhs>
  constexpr auto _eval(this Self const& s, Rhs const& r) {
    using common = std::common_type_t<T, typename Rhs::type>;
    vec          o;
    constexpr Op op;
    for (u64 i : _range)
      o[i] = op((common) s[i], (common) r[i]);
    return o;
  }

  template <typename Op, typename Self, typename Rhs>
  constexpr decltype(auto) _perf(this Self&& s, Rhs const& r) {
    constexpr Op op;
    for (u64 i : _range)
      op(s[i], (T) r[i]);
    return std::forward_like<Self>(s);
  }

  static constexpr auto _range = std::views::iota(u64{}, Cap);

  T _v[Cap]{};
};

template <arithmetic T = float>
using vec2 = vec<T, 2>;

template <arithmetic T = float>
using vec4 = vec<T, 4>;

using vec2f = vec2<>;

using vec2i   = vec2<int>;
using vec2i8  = vec2<i8>;
using vec2i16 = vec2<i16>;
using vec2i32 = vec2<i32>;
using vec2i64 = vec2<i64>;

using vec2u8  = vec2<u8>;
using vec2u16 = vec2<u16>;
using vec2u32 = vec2<u32>;
using vec2u64 = vec2<u64>;

using vec4f = vec4<>;

using vec4i   = vec4<int>;
using vec4i8  = vec4<i8>;
using vec4i16 = vec4<i16>;
using vec4i32 = vec4<i32>;
using vec4i64 = vec4<i64>;

using vec4u8  = vec4<u8>;
using vec4u16 = vec4<u16>;
using vec4u32 = vec4<u32>;
using vec4u64 = vec4<u64>;

}

#endif