/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "../int.h"
#include "shader.h"

namespace aeth {

class glprog final {
  friend class glprogguard;

 public:
  glprog() = default;

  glprog(glprog&& o);
  glprog& operator=(glprog&& o);

  glprog(glprog const&)            = delete;
  glprog& operator=(glprog const&) = delete;

  ~glprog();

  static glprog create();

  void release();
  void attachshader(glshader const& s);
  void detachshader(glshader const& s);
  void equip();
  void unequip();

  bool link();

 private:
  glprog& _mov(glprog& o);

  u32 _id = 0;
};

} /* namespace aether */