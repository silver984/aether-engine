/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "testcomp.hpp"
#include "node.hpp"

namespace aether {

bool testcomp::_init(void*) {
  if (!nodecomp::_init(nullptr))
    return false;
  _tc = this->owner()->addcomp<transformcomp>();
  return _tc != nullptr;
}

void testcomp::_draw() {
  nodecomp::_draw();
}

}