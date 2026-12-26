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

  strongref<class node> owner() const {
    return _owner.get();
  }

 protected:
  virtual bool _init(void*) {
    return true;
  }

  virtual void _update(float dt) {}
  virtual void _visit() {}
  virtual void _draw() {}

  virtual void _on_owner_parented() {}
  virtual void _on_owner_removed() {}

 private:
  bool _initnvi(void* data) {
    return _init(data);
  }

  weakref<class node>  _owner;
  context const* const _ctx;

  friend class node;
};

template <typename T>
concept isnodecomp = std::derived_from<T, nodecomp> && !std::same_as<T, nodecomp>;

}

#endif