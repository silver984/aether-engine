/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_NODE_HPP__
#define __AETHER_NODE_HPP__

#include "context.hpp"
#include "ref.hpp"

#include <vector>

namespace aether {

class node final : public thisref<node> {
 public:
  node(context const* ctx)
    : _ctx(ctx) {}

  static strongref<node> create(context const* ctx);

  void addchild(strongref<node> const& o);
  bool rmvchild(strongref<node> const& o);
  bool contains(strongref<node> const& o);

 private:
  void _update(float dt);
  void _draw();

  bool _isdescendentof(strongref<node> const& o) const;

  std::vector<strongref<node>> _children;
  weakref<node>                _parent;
  context const*               _ctx;
};

}

#endif