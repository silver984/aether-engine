// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

namespace aether {

struct add_t final {
  template <typename Lhs, typename Rhs>
  constexpr decltype(auto) operator()(Lhs lhs, Rhs rhs) const {
    return lhs + rhs;
  }
};

struct add_assign_t final {
  template <typename Lhs, typename Rhs>
  constexpr Lhs& operator()(Lhs& lhs, Rhs rhs) const {
    return lhs += rhs;
  }
};

struct subtr_t final {
  template <typename Lhs, typename Rhs>
  constexpr decltype(auto) operator()(Lhs lhs, Rhs rhs) const {
    return lhs - rhs;
  }
};

struct subtr_assign_t final {
  template <typename Lhs, typename Rhs>
  constexpr Lhs& operator()(Lhs& lhs, Rhs rhs) const {
    return lhs -= rhs;
  }
};

struct mult_t final {
  template <typename Lhs, typename Rhs>
  constexpr decltype(auto) operator()(Lhs lhs, Rhs rhs) const {
    return lhs * rhs;
  }
};

struct mult_assign_t final {
  template <typename Lhs, typename Rhs>
  constexpr Lhs& operator()(Lhs& lhs, Rhs rhs) const {
    return lhs *= rhs;
  }
};

struct div_t final {
  template <typename Lhs, typename Rhs>
  constexpr decltype(auto) operator()(Lhs lhs, Rhs rhs) const {
    return lhs / rhs;
  }
};

struct div_assign_t final {
  template <typename Lhs, typename Rhs>
  constexpr Lhs& operator()(Lhs& lhs, Rhs rhs) const {
    return lhs /= rhs;
  }
};

} // namespace aether