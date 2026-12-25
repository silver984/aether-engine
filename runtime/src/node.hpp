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

/* todo: components */
class node final : public thisref<node> {
 public:
  node(context const* ctx)
    : _ctx(ctx) {}

  static strongref<node> create(context const* ctx);

  bool addchild(strongref<node> const& o);

  bool removechild(strongref<node> const& o);
  bool removefromparent();

  bool containschild(strongref<node> const& o);

  strongref<class scene> getscene() const;

 private:
  void _update(float dt);
  void _draw();

  bool _isdescendentof(strongref<node> const& o) const;

  std::vector<strongref<node>> _children;
  weakref<node>                _parent;
  weakref<class scene>         _scene;
  context const* const         _ctx;

  friend class scene;
};

}

#endif