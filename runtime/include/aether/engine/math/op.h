// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_ENGINE_MATH_OP_H__
#define __AETHER_ENGINE_MATH_OP_H__

namespace aether {

struct add_t final {
  template <typename lhs_t, typename rhs_t>
  constexpr decltype(auto) operator()(lhs_t lhs, rhs_t rhs) const {
    return lhs + rhs;
  }
};

struct add_assign_t final {
  template <typename lhs_t, typename rhs_t>
  constexpr lhs_t& operator()(lhs_t& lhs, rhs_t rhs) const {
    return lhs += rhs;
  }
};

struct subtr_t final {
  template <typename lhs_t, typename rhs_t>
  constexpr decltype(auto) operator()(lhs_t lhs, rhs_t rhs) const {
    return lhs - rhs;
  }
};

struct subtr_assign_t final {
  template <typename lhs_t, typename rhs_t>
  constexpr lhs_t& operator()(lhs_t& lhs, rhs_t rhs) const {
    return lhs -= rhs;
  }
};

struct mult_t final {
  template <typename lhs_t, typename rhs_t>
  constexpr decltype(auto) operator()(lhs_t lhs, rhs_t rhs) const {
    return lhs * rhs;
  }
};

struct mult_assign_t final {
  template <typename lhs_t, typename rhs_t>
  constexpr lhs_t& operator()(lhs_t& lhs, rhs_t rhs) const {
    return lhs *= rhs;
  }
};

struct div_t final {
  template <typename lhs_t, typename rhs_t>
  constexpr decltype(auto) operator()(lhs_t lhs, rhs_t rhs) const {
    return lhs / rhs;
  }
};

struct div_assign_t final {
  template <typename lhs_t, typename rhs_t>
  constexpr lhs_t& operator()(lhs_t& lhs, rhs_t rhs) const {
    return lhs /= rhs;
  }
};

} // namespace aether

#endif // __AETHER_ENGINE_MATH_OP_H__