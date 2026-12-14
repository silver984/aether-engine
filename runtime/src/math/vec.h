// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include "operations.h"

#include <cstddef>
#include <ranges>
#include <type_traits>
#include <utility>

namespace aether {

template <typename T>
concept vec_type = requires { typename T::aether_vec_type; };

template <typename A, typename B>
concept same_capacity_vec_types = requires {
  requires vec_type<A>;
  requires vec_type<B>;
  requires A::capacity == B::capacity;
};

template <template <typename> typename Derived, typename ValueType, size_t Capacity>
  requires std::is_arithmetic_v<ValueType>
class vec {
 public:
  using aether_vec_type = void;
  using value_type      = ValueType;

  template <typename Self>
  constexpr decltype(auto) operator+(this Self&& self) {
    return std::forward_like<Self>(self);
  }

  template <typename Self>
  constexpr auto operator-(this Self const& self) {
    Self out;
    for (size_t i : _range) out[i] = -self[i];
    return out;
  }

  template <typename Self, typename Rhs>
    requires same_capacity_vec_types<Self, Rhs>
  constexpr auto operator+(this Self const& self, Rhs const& rhs) {
    return self.template _eval<add_t>(rhs);
  }

  template <typename Self, typename Rhs>
    requires same_capacity_vec_types<Self, Rhs>
  constexpr auto operator-(this Self const& self, Rhs const& rhs) {
    return self.template _eval<subtr_t>(rhs);
  }

  template <typename Self, typename Rhs>
    requires same_capacity_vec_types<Self, Rhs>
  constexpr auto operator*(this Self const& self, Rhs const& rhs) {
    return self.template _eval<mult_t>(rhs);
  }

  template <typename Self, typename Rhs>
    requires same_capacity_vec_types<Self, Rhs>
  constexpr auto operator/(this Self const& self, Rhs const& rhs) {
    return self.template _eval<div_t>(rhs);
  }

  template <typename Self, typename Rhs>
    requires same_capacity_vec_types<Self, Rhs>
  constexpr decltype(auto) operator+=(this Self&& self, Rhs const& rhs) {
    return std::forward_like<Self>(self).template _perf<add_assign_t>(rhs);
  }

  template <typename Self, typename Rhs>
    requires same_capacity_vec_types<Self, Rhs>
  constexpr decltype(auto) operator-=(this Self&& self, Rhs const& rhs) {
    return std::forward_like<Self>(self).template _perf<subtr_assign_t>(rhs);
  }

  template <typename Self, typename Rhs>
    requires same_capacity_vec_types<Self, Rhs>
  constexpr decltype(auto) operator*=(this Self&& self, Rhs const& rhs) {
    return std::forward_like<Self>(self).template _perf<mult_assign_t>(rhs);
  }

  template <typename Self, typename Rhs>
    requires same_capacity_vec_types<Self, Rhs>
  constexpr decltype(auto) operator/=(this Self&& self, Rhs const& rhs) {
    return std::forward_like<Self>(self).template _perf<div_assign_t>(rhs);
  }

  template <typename Self, typename Rhs>
    requires same_capacity_vec_types<Self, Rhs>
  constexpr bool operator==(this Self const& self, Rhs const& rhs) {
    for (size_t i : _range)
      if (self[i] != rhs[i]) return false;
    return true;
  }

  template <typename Self, typename Rhs>
    requires same_capacity_vec_types<Self, Rhs>
  constexpr bool operator!=(this Self const& self, Rhs const& rhs) {
    return !(self == rhs);
  }

  template <typename Self, typename Other>
    requires same_capacity_vec_types<Self, Other>
  constexpr explicit operator Other(this Self const& self) {
    Other out;
    for (size_t i : _range) out[i] = static_cast<Other::value_type>(self[i]);
    return out;
  }

  static constexpr size_t capacity = Capacity;

 private:
  template <typename Operation, typename Self, typename Rhs>
  constexpr auto _eval(this Self const& self, Rhs const& rhs) {
    using common_val_t = std::common_type_t<ValueType, typename Rhs::value_type>;
    Derived<common_val_t> out;
    constexpr Operation   op;
    for (size_t i : _range) out[i] = op(static_cast<common_val_t>(self[i]), static_cast<common_val_t>(rhs[i]));
    return out;
  }

  template <typename Operation, typename Self, typename Rhs>
  constexpr decltype(auto) _perf(this Self&& self, Rhs const& rhs) {
    constexpr Operation op;
    for (size_t i : _range) op(self[i], static_cast<ValueType>(rhs[i]));
    return std::forward_like<Self>(self);
  }

  static constexpr auto _range = std::views::iota(size_t{}, Capacity);
};

} // namespace aether