/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_SCENESYS_HPP__
#define __AETHER_SCENESYS_HPP__

#include "context.hpp"
#include "scene.hpp"

namespace aether {

class scenesys final {
 public:
  scenesys() {}
  scenesys(scenesys const&) = delete;
  scenesys(scenesys&&)      = delete;

  scenesys& operator=(scenesys const&) = delete;
  scenesys& operator=(scenesys&&)      = delete;

  template <isscene T, typename... Args>
  bool switchto(Args&&... args) {
    if (_pendingscene)
      return false; /* theres already a pending scene */
    _pendingscene = scene::create<T>(_ctx, std::forward<Args>(args)...);
    return _pendingscene != nullptr;
  }

 private:
  void _init(context const* ctx);
  void _shutdown();

  void _update(float dt);
  void _draw();

  strongref<scene> _curscene;
  strongref<scene> _pendingscene;
  context const*   _ctx = nullptr;

  friend class app;
};

}

#endif