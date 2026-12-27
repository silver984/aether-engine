/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_FRAMEPACER_HPP__
#define __AETHER_FRAMEPACER_HPP__

#include "primtypes.hpp"

namespace aether {

class framepacer final {
 public:
  explicit framepacer(u32 tarfps);

  void set(u32 v);
  void sync();
  void nap();

 private:
  u64 _nextns;
  u64 _ns;
  u32 _tarfps;
};

}

#endif