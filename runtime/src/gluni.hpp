/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_GLUNI_HPP__
#define __AETHER_GLUNI_HPP__

#include "glprog.hpp"
#include "mat3.hpp"
#include "vectypes.hpp"

#include <string_view>

namespace aether {

class gluni final {
 public:
  gluni() = default;

  static gluni from(glprog const& p, std::string_view s);

  void mat3fv(mat3 const& o);
  void uni4f(vec4f o);
  void uni1i(int o);

 private:
  int _loc{};
};

}

#endif