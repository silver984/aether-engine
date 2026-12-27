/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_UNIFORM_HPP__
#define __AETHER_UNIFORM_HPP__

#include "mat3.hpp"
#include "shaderprog.hpp"
#include "vectypes.hpp"

#include <string_view>

namespace aether {

class uniform final {
 public:
  uniform() {}

  static uniform from(shaderprog const& p, std::string_view s);

  void mat3fv(mat3 const& o);
  void uni4f(vec4f32 o);
  void uni1i(i32 o);

 private:
  i32 _loc{};
};

}

#endif