/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_GLPROG_HPP__
#define __AETHER_GLPROG_HPP__

#include "glshader.hpp"
#include "int.hpp"

namespace aether {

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

  void use();
  void unuse();

  bool link();

 private:
  glprog& _mov(glprog& o);

  u32 _curuse() const;

  u32 _id{};
  u32 _prevuse{};

  friend class gluni;
};

}

#endif