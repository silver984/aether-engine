/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_MATHOPS_HPP__
#define __AETHER_MATHOPS_HPP__

namespace aether {

struct add final {
  template <typename Lhs, typename Rhs>
  constexpr decltype(auto) operator()(Lhs lhs, Rhs rhs) const {
    return lhs + rhs;
  }
};

struct add_assign final {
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

struct subtr_assign final {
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

struct mult_assign final {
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

struct div_assign final {
  template <typename Lhs, typename Rhs>
  constexpr Lhs& operator()(Lhs& lhs, Rhs rhs) const {
    return lhs /= rhs;
  }
};

}

#endif