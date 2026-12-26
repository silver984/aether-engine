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
    : _ctx(ctx) {}

  virtual ~scene() {}

  strongref<node> root() const {
    return _root;
  }

 protected:
  virtual bool _init(void* data);
  virtual void _update(float dt);
  virtual void _draw();

  context const* const _ctx;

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