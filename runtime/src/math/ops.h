/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

namespace aeth {

struct add final {
  template <typename Lhs, typename Rhs>
  constexpr decltype(auto) operator()(Lhs lhs, Rhs rhs) const {
    return lhs + rhs;
  }
};

struct addassign final {
  template <typename Lhs, typename Rhs>
  constexpr Lhs& operator()(Lhs& lhs, Rhs rhs) const {
    return lhs += rhs;
  }
};

struct subtr final {
  template <typename Lhs, typename Rhs>
  constexpr decltype(auto) operator()(Lhs lhs, Rhs rhs) const {
    return lhs - rhs;
  }
};

struct subtrassign final {
  template <typename Lhs, typename Rhs>
  constexpr Lhs& operator()(Lhs& lhs, Rhs rhs) const {
    return lhs -= rhs;
  }
};

struct mult final {
  template <typename Lhs, typename Rhs>
  constexpr decltype(auto) operator()(Lhs lhs, Rhs rhs) const {
    return lhs * rhs;
  }
};

struct multassign final {
  template <typename Lhs, typename Rhs>
  constexpr Lhs& operator()(Lhs& lhs, Rhs rhs) const {
    return lhs *= rhs;
  }
};

struct div final {
  template <typename Lhs, typename Rhs>
  constexpr decltype(auto) operator()(Lhs lhs, Rhs rhs) const {
    return lhs / rhs;
  }
};

struct divassign final {
  template <typename Lhs, typename Rhs>
  constexpr Lhs& operator()(Lhs& lhs, Rhs rhs) const {
    return lhs /= rhs;
  }
};

} /* namespace aether */