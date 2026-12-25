/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_NODECOMP_HPP__
#define __AETHER_NODECOMP_HPP__

#include "context.hpp"
#include "ref.hpp"

namespace aether {

template <typename T>
concept isnodecomp = std::derived_from<T, class nodecomp> && !std::same_as<T, class nodecomp>;

class nodecomp {
 public:
  nodecomp(context const* ctx, strongref<class node> const& n)
    : _node(n)
    , _ctx(ctx) {}

  virtual ~nodecomp() {}

 protected:
  /* not all components need to update and draw */
  /* maybe consider a different approach? */
  void _update(float dt) {}
  void _draw() {}

 private:
  weakref<class node>  _node;
  context const* const _ctx;

  friend class node;
};

}

#endif