/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "../math/mat3.h"
#include "../math/vec4.h"
#include "prog.h"

#include <string_view>

namespace aeth {

class gluni final {
 public:
  gluni() = default;

  static gluni from(glprog const& p, std::string_view s);

  void mat3fv(mat3 const& o);
  void uni4f(vec4<> o);
  void uni1i(int o);

 private:
  int _loc{};
};

} /* namespace aeth */