/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "ops.h"

#include <cstddef>
#include <ranges>
#include <type_traits>
#include <utility>

namespace aeth {

template <typename T>
concept vectype = requires { typename T::aeth_vec; };

template <typename A, typename B>
concept samecap_vectype = requires {
  requires vectype<A>;
  requires vectype<B>;
  requires A::capacity == B::capacity;
};

template <template <typename> typename Der, typename ValType, size_t Cap>
  requires std::is_arithmetic_v<ValType>
class vec {
 public:
  using aeth_vec = void;
  using valtype  = ValType;

  template <typename Self>
  constexpr decltype(auto) operator+(this Self&& s) {
    return std::forward_like<Self>(s);
  }

  template <typename Self>
  constexpr auto operator-(this Self const& s) {
    Self out;
    for (size_t i : _range)
      out[i] = -s[i];
    return out;
  }

  template <typename Self, typename Rhs>
    requires samecap_vectype<Self, Rhs>
  constexpr auto operator+(this Self const& s, Rhs const& r) {
    return s.template _eval<add>(r);
  }

  template <typename Self, typename Rhs>
    requires samecap_vectype<Self, Rhs>
  constexpr auto operator-(this Self const& s, Rhs const& r) {
    return s.template _eval<subtr>(r);
  }

  template <typename Self, typename Rhs>
    requires samecap_vectype<Self, Rhs>
  constexpr auto operator*(this Self const& s, Rhs const& r) {
    return s.template _eval<mult>(r);
  }

  template <typename Self, typename Rhs>
    requires samecap_vectype<Self, Rhs>
  constexpr auto operator/(this Self const& s, Rhs const& r) {
    return s.template _eval<div>(r);
  }

  template <typename Self, typename Rhs>
    requires samecap_vectype<Self, Rhs>
  constexpr decltype(auto) operator+=(this Self&& s, Rhs const& r) {
    return std::forward_like<Self>(s).template _perf<add_asgn>(r);
  }

  template <typename Self, typename Rhs>
    requires samecap_vectype<Self, Rhs>
  constexpr decltype(auto) operator-=(this Self&& s, Rhs const& r) {
    return std::forward_like<Self>(s).template _perf<subtr_asgn>(r);
  }

  template <typename Self, typename Rhs>
    requires samecap_vectype<Self, Rhs>
  constexpr decltype(auto) operator*=(this Self&& s, Rhs const& r) {
    return std::forward_like<Self>(s).template _perf<mult_asgn>(r);
  }

  template <typename Self, typename Rhs>
    requires samecap_vectype<Self, Rhs>
  constexpr decltype(auto) operator/=(this Self&& s, Rhs const& r) {
    return std::forward_like<Self>(s).template _perf<div_asgn>(r);
  }

  template <typename Self, typename Rhs>
    requires samecap_vectype<Self, Rhs>
  constexpr bool operator==(this Self const& s, Rhs const& r) {
    for (size_t i : _range) {
      if (s[i] != r[i])
        return false;
    }
    return true;
  }

  template <typename Self, typename Rhs>
    requires samecap_vectype<Self, Rhs>
  constexpr bool operator!=(this Self const& s, Rhs const& r) {
    return !(s == r);
  }

  template <typename Self, typename Other>
    requires samecap_vectype<Self, Other>
  constexpr explicit operator Other(this Self const& s) {
    Other out;
    for (size_t i : _range)
      out[i] = static_cast<typename Other::valtype>(s[i]);
    return out;
  }

  static constexpr size_t capacity = Cap;

 private:
  template <typename Op, typename Self, typename Rhs>
  constexpr auto _eval(this Self const& s, Rhs const& r) {
    using cmn_valtype = std::common_type_t<ValType, typename Rhs::valtype>;
    Der<cmn_valtype> out;
    constexpr Op     op;
    for (size_t i : _range)
      out[i] = op(static_cast<cmn_valtype>(s[i]), static_cast<cmn_valtype>(r[i]));
    return out;
  }

  template <typename Op, typename Self, typename Rhs>
  constexpr decltype(auto) _perf(this Self&& s, Rhs const& r) {
    constexpr Op op;
    for (size_t i : _range)
      op(s[i], static_cast<ValType>(r[i]));
    return std::forward_like<Self>(s);
  }

  static constexpr auto _range = std::views::iota(size_t{}, Cap);
};

} /* namespace aether */