/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_NODECOMP_HPP__
#define __AETHER_NODECOMP_HPP__

#include "context.hpp"
#include "ref.hpp"

namespace aether {

class nodecomp {
 public:
  nodecomp(context const* ctx)
    : _ctx(ctx) {}

  virtual ~nodecomp() {}

 protected:
  virtual bool _init(void* data) {
    return true;
  }

  /* not all components need to update and draw */
  /* maybe consider a different approach? */

  virtual void _update(float dt) {}
  virtual void _draw() {}

 private:
  bool _initnvi(void* data) {
    return _init(data);
  }

  weakref<class node>  _node;
  context const* const _ctx;

  friend class node;
};

template <typename T>
concept isnodecomp = std::derived_from<T, nodecomp> && !std::same_as<T, nodecomp>;

}

#endif