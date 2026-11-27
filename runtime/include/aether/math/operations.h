// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_OPERATIONS_H_
#define AETHER_OPERATIONS_H_

namespace aether {

struct addition final {
  template <typename Lhs, typename Rhs>
    requires requires(Lhs lhs, Rhs rhs) { lhs + rhs; }
  [[nodiscard]] constexpr decltype(auto) operator()(Lhs lhs, Rhs rhs) const {
    return lhs + rhs;
  }
};

struct addition_assign final {
  template <typename Lhs, typename Rhs>
    requires requires(Lhs lhs, Rhs rhs) { lhs += rhs; }
  constexpr Lhs& operator()(Lhs& lhs, Rhs rhs) const {
    return lhs += rhs;
  }
};

struct subtraction final {
  template <typename Lhs, typename Rhs>
    requires requires(Lhs lhs, Rhs rhs) { lhs - rhs; }
  [[nodiscard]] constexpr decltype(auto) operator()(Lhs lhs, Rhs rhs) const {
    return lhs - rhs;
  }
};

struct subtraction_assign final {
  template <typename Lhs, typename Rhs>
    requires requires(Lhs lhs, Rhs rhs) { lhs -= rhs; }
  constexpr Lhs& operator()(Lhs& lhs, Rhs rhs) const {
    return lhs -= rhs;
  }
};

struct multiplication final {
  template <typename Lhs, typename Rhs>
    requires requires(Lhs lhs, Rhs rhs) { lhs * rhs; }
  [[nodiscard]] constexpr decltype(auto) operator()(Lhs lhs, Rhs rhs) const {
    return lhs * rhs;
  }
};

struct multiplication_assign final {
  template <typename Lhs, typename Rhs>
    requires requires(Lhs lhs, Rhs rhs) { lhs *= rhs; }
  constexpr Lhs& operator()(Lhs& lhs, Rhs rhs) const {
    return lhs *= rhs;
  }
};

struct division final {
  template <typename Lhs, typename Rhs>
    requires requires(Lhs lhs, Rhs rhs) { lhs / rhs; }
  [[nodiscard]] constexpr decltype(auto) operator()(Lhs lhs, Rhs rhs) const {
    return lhs / rhs;
  }
};

struct division_assign final {
  template <typename Lhs, typename Rhs>
    requires requires(Lhs lhs, Rhs rhs) { lhs /= rhs; }
  constexpr Lhs& operator()(Lhs& lhs, Rhs rhs) const {
    return lhs /= rhs;
  }
};

} // namespace aether

#endif // AETHER_OPERATIONS_H_