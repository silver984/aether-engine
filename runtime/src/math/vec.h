// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include "operations.h"

#include <cstddef>
#include <ranges>
#include <type_traits>
#include <utility>

namespace aether {

template <typename a_t, typename b_t>
concept same_capacity_c = requires {
  typename a_t::aether_vec_t;
  typename b_t::aether_vec_t;
  requires a_t::capacity == b_t::capacity;
};

template <template <typename> typename derived_t, typename val_t, size_t capacity_v>
  requires std::is_arithmetic_v<val_t>
class vec {
 public:
  using aether_vec_t = void;
  using val_t_t      = val_t;

  template <typename rhs_t>
  static constexpr derived_t<val_t> convert(rhs_t const& rhs) {
    return derived_t<val_t>(static_cast<val_t>(rhs.x), static_cast<val_t>(rhs.y));
  }

  template <typename self_t>
  constexpr decltype(auto) operator+(this self_t&& self) {
    return std::forward_like<self_t>(self);
  }

  template <typename self_t>
  constexpr auto operator-(this self_t const& self) {
    self_t out;

    for (size_t i : range) {
      out[i] = -self[i];
    }

    return out;
  }

  template <typename self_t, typename rhs_t>
    requires same_capacity_c<self_t, rhs_t>
  constexpr auto operator+(this self_t const& self, rhs_t const& rhs) {
    return self.template _eval<add_t>(rhs);
  }

  template <typename self_t, typename rhs_t>
    requires same_capacity_c<self_t, rhs_t>
  constexpr auto operator-(this self_t const& self, rhs_t const& rhs) {
    return self.template _eval<subtr_t>(rhs);
  }

  template <typename self_t, typename rhs_t>
    requires same_capacity_c<self_t, rhs_t>
  constexpr auto operator*(this self_t const& self, rhs_t const& rhs) {
    return self.template _eval<mult_t>(rhs);
  }

  template <typename self_t, typename rhs_t>
    requires same_capacity_c<self_t, rhs_t>
  constexpr auto operator/(this self_t const& self, rhs_t const& rhs) {
    return self.template _eval<div_t>(rhs);
  }

  template <typename self_t, typename rhs_t>
    requires same_capacity_c<self_t, rhs_t>
  constexpr decltype(auto) operator+=(this self_t&& self, rhs_t const& rhs) {
    return std::forward_like<self_t>(self).template _perf<add_assign_t>(rhs);
  }

  template <typename self_t, typename rhs_t>
    requires same_capacity_c<self_t, rhs_t>
  constexpr decltype(auto) operator-=(this self_t&& self, rhs_t const& rhs) {
    return std::forward_like<self_t>(self).template _perf<subtr_assign_t>(rhs);
  }

  template <typename self_t, typename rhs_t>
    requires same_capacity_c<self_t, rhs_t>
  constexpr decltype(auto) operator*=(this self_t&& self, rhs_t const& rhs) {
    return std::forward_like<self_t>(self).template _perf<mult_assign_t>(rhs);
  }

  template <typename self_t, typename rhs_t>
    requires same_capacity_c<self_t, rhs_t>
  constexpr decltype(auto) operator/=(this self_t&& self, rhs_t const& rhs) {
    return std::forward_like<self_t>(self).template _perf<div_assign_t>(rhs);
  }

  template <typename self_t, typename rhs_t>
    requires same_capacity_c<self_t, rhs_t>
  constexpr bool operator==(this self_t const& self, rhs_t const& rhs) {
    for (size_t i : range) {
      if (self[i] != rhs[i]) {
        return false;
      }
    }

    return true;
  }

  template <typename self_t, typename rhs_t>
    requires same_capacity_c<self_t, rhs_t>
  constexpr bool operator!=(this self_t const& self, rhs_t const& rhs) {
    return !(self == rhs);
  }

  static constexpr size_t capacity = capacity_v;
  static constexpr auto   range    = std::views::iota(size_t{}, capacity_v);

 private:
  template <typename op_t, typename self_t, typename rhs_t>
  constexpr auto _eval(this self_t const& self, rhs_t const& rhs) {
    using cmn_val_t = std::common_type_t<val_t, typename rhs_t::val_t_t>;

    derived_t<cmn_val_t> out;
    constexpr op_t       op;

    for (size_t i : range) {
      out[i] = op(static_cast<cmn_val_t>(self[i]), static_cast<cmn_val_t>(rhs[i]));
    }

    return out;
  }

  template <typename op_t, typename self_t, typename rhs_t>
  constexpr decltype(auto) _perf(this self_t&& self, rhs_t const& rhs) {
    constexpr op_t op;

    for (size_t i : range) {
      op(self[i], (val_t) rhs[i]);
    }

    return std::forward_like<self_t>(self);
  }
};

} // namespace aether