/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_TESTCOMP_HPP__
#define __AETHER_TESTCOMP_HPP__

#include "transformcomp.hpp"

namespace aether {

class testcomp : public nodecomp {
 public:
  using nodecomp::nodecomp;

 protected:
  bool _init(void*) override;
  void _draw() override;

 private:
  strongref<transformcomp> _tc;
};

}

#endif