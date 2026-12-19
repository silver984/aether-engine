/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "../int.h"

namespace aeth {

class glvtxarr final {
 public:
  glvtxarr() = default;

  glvtxarr(glvtxarr&& o);
  glvtxarr& operator=(glvtxarr&& o);

  glvtxarr(glvtxarr const&)            = delete;
  glvtxarr& operator=(glvtxarr const&) = delete;

  ~glvtxarr();

  static glvtxarr create();

 private:
  u32 _id = 0;
};

}