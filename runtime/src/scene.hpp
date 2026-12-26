/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_SCENE_HPP__
#define __AETHER_SCENE_HPP__

#include "node.hpp"

namespace aether {

class scene : public thisref<scene> {
 public:
  scene(context const* ctx)
    : ctx(ctx) {}

  virtual ~scene() {}

  strongref<node> add(strongref<node> const& o);

  strongref<node> root() const {
    return _root;
  }

  context const* const ctx;

 protected:
  virtual bool _init(void*);
  virtual void _update(float dt);
  virtual void _draw();

 private:
  bool _initnvi(void* data) {
    return _init(data);
  }

  strongref<node> _root;

  friend class scenesys;
};

template <typename T>
concept isscene = std::derived_from<T, scene> && !std::same_as<T, scene>;

}

#endif