/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_SCENE_HPP__
#define __AETHER_SCENE_HPP__

#include "assert.hpp"
#include "mem.hpp"
#include "node.hpp"

#include <utility>

namespace aether {

template <typename T>
concept isscene = std::derived_from<T, class scene> && !std::same_as<T, class scene>;

class scene : public thisref<scene> {
 public:
  scene(context const* ctx)
    : _ctx(ctx) {}

  virtual ~scene() {}

  /* couldve been uniqref instead but strongref is better suited for lua */
  /* forcing ownership on that kind of language just isnt idiomatic */
  template <isscene T, typename... Args>
  static strongref<T> create(context const* ctx, Args&&... args) {
    AETHER_ASSERTNULL(ctx);
    T* p = mem::alloc<T>(ctx, std::forward<Args>(args)...);
    if (!p)
      return nullptr;
    strongref<T> o(p);
    if (o && o->_initnvi())
      return o;
    mem::free(p);
    return nullptr;
  }

  strongref<node> root() const {
    return _root;
  }

 protected:
  bool _init();
  void _update(float dt);
  void _draw();

 private:
  bool _initnvi() {
    /* bypass calling derived's init function via polymorphism */
    return _init();
  }

  strongref<node>      _root;
  context const* const _ctx;

  friend class scenesys;
};

}

#endif