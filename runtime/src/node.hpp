/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_NODE_HPP__
#define __AETHER_NODE_HPP__

#include "strongref.hpp"
#include "thisref.hpp"
#include "weakref.hpp"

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