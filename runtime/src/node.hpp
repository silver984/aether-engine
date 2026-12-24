/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_NODE_HPP__
#define __AETHER_NODE_HPP__

#include "strongref.h"
#include "thisref.h"
#include "weakref.h"

#include <vector>

namespace aether {

class node final : public thisref<node> {
 public:
 private:
  std::vector<strongref<node>> _children;
  weakref<node>                _parent;
};

}

#endif