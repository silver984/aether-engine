/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "../int.h"
#include "shader.h"

namespace aeth {

class glprog final {

 public:
  glprog()              = default;
  glprog(glprog const&) = delete;
  glprog(glprog&& o);

  ~glprog();

  glprog& operator=(glprog const&) = delete;
  glprog& operator=(glprog&& o);

  static glprog create();

  void release();
  void attach(glshader const& s);
  void detach(glshader const& s);

  bool link();

 private:
  glprog& _mov(glprog& o);

  u32 _id{};

  friend class glprog_usegrd;
  friend class gluni;
};

class glprog_usegrd final {
 public:
  glprog_usegrd(glprog const& p);
  ~glprog_usegrd();

 private:
  int _prev{};
};

} /* namespace aether */