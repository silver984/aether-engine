/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "../int.h"

namespace aeth {

class framepacer final {
 public:
  explicit framepacer(u32 tarfps);

  void settargetfps(u32 v);
  void sync();
  void nap();

 private:
  u64 _nextns;
  u64 _ns;

  u32 _tarfps;
};

} /* namespace aether */