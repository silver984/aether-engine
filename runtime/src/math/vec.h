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
concept samecapacityvectype = requires {
  requires vectype<A>;
  requires vectype<B>;
  requires A::capacity == B::capacity;
};

template <template <typename> typename Derived, typename ValType, size_t Capacity>
  requires std::is_arithmetic_v<ValType>
class vec {
 public:
  using aeth_vec = void;
  using valtype  = ValType;

  template <typename Self>
  constexpr decltype(auto) operator+(this Self&& self) {
    return std::forward_like<Self>(self);
  }

  template <typename Self>
  constexpr auto operator-(this Self const& self) {
    Self out;
    for (size_t i : _range)
      out[i] = -self[i];
    return out;
  }

  template <typename Self, typename Rhs>
    requires samecapacityvectype<Self, Rhs>
  constexpr auto operator+(this Self const& self, Rhs const& rhs) {
    return self.template _eval<add>(rhs);
  }

  template <typename Self, typename Rhs>
    requires samecapacityvectype<Self, Rhs>
  constexpr auto operator-(this Self const& self, Rhs const& rhs) {
    return self.template _eval<subtr>(rhs);
  }

  template <typename Self, typename Rhs>
    requires samecapacityvectype<Self, Rhs>
  constexpr auto operator*(this Self const& self, Rhs const& rhs) {
    return self.template _eval<mult>(rhs);
  }

  template <typename Self, typename Rhs>
    requires samecapacityvectype<Self, Rhs>
  constexpr auto operator/(this Self const& self, Rhs const& rhs) {
    return self.template _eval<div>(rhs);
  }

  template <typename Self, typename Rhs>
    requires samecapacityvectype<Self, Rhs>
  constexpr decltype(auto) operator+=(this Self&& self, Rhs const& rhs) {
    return std::forward_like<Self>(self).template _perf<addassign>(rhs);
  }

  template <typename Self, typename Rhs>
    requires samecapacityvectype<Self, Rhs>
  constexpr decltype(auto) operator-=(this Self&& self, Rhs const& rhs) {
    return std::forward_like<Self>(self).template _perf<subtrassign>(rhs);
  }

  template <typename Self, typename Rhs>
    requires samecapacityvectype<Self, Rhs>
  constexpr decltype(auto) operator*=(this Self&& self, Rhs const& rhs) {
    return std::forward_like<Self>(self).template _perf<multassign>(rhs);
  }

  template <typename Self, typename Rhs>
    requires samecapacityvectype<Self, Rhs>
  constexpr decltype(auto) operator/=(this Self&& self, Rhs const& rhs) {
    return std::forward_like<Self>(self).template _perf<divassign>(rhs);
  }

  template <typename Self, typename Rhs>
    requires samecapacityvectype<Self, Rhs>
  constexpr bool operator==(this Self const& self, Rhs const& rhs) {
    for (size_t i : _range) {
      if (self[i] != rhs[i])
        return false;
    }
    return true;
  }

  template <typename Self, typename Rhs>
    requires samecapacityvectype<Self, Rhs>
  constexpr bool operator!=(this Self const& self, Rhs const& rhs) {
    return !(self == rhs);
  }

  template <typename Self, typename Other>
    requires samecapacityvectype<Self, Other>
  constexpr explicit operator Other(this Self const& self) {
    Other out;
    for (size_t i : _range)
      out[i] = static_cast<typename Other::valtype>(self[i]);
    return out;
  }

  static constexpr size_t capacity = Capacity;

 private:
  template <typename Op, typename Self, typename Rhs>
  constexpr auto _eval(this Self const& self, Rhs const& rhs) {
    using common_val_t = std::common_type_t<ValType, typename Rhs::valtype>;
    Derived<common_val_t> out;
    constexpr Op          op;
    for (size_t i : _range)
      out[i] = op(static_cast<common_val_t>(self[i]), static_cast<common_val_t>(rhs[i]));
    return out;
  }

  template <typename Op, typename Self, typename Rhs>
  constexpr decltype(auto) _perf(this Self&& self, Rhs const& rhs) {
    constexpr Op op;
    for (size_t i : _range)
      op(self[i], (ValType) rhs[i]);
    return std::forward_like<Self>(self);
  }

  static constexpr auto _range = std::views::iota(size_t{}, Capacity);
};

} /* namespace aether */