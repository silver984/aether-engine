/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_SCENESYS_HPP__
#define __AETHER_SCENESYS_HPP__

#include "context.hpp"
#include "mem.hpp"
#include "scene.hpp"

namespace aether {

class scenesys final {
 public:
  scenesys() {}
  scenesys(scenesys const&) = delete;
  scenesys(scenesys&&)      = delete;

  scenesys& operator=(scenesys const&) = delete;
  scenesys& operator=(scenesys&&)      = delete;

  template <isscene T>
  bool switchto(void* data = nullptr) {
    /* return if theres already a pending scene */
    if (_pendingscene)
      return false;
    T* p = mem::alloc<T>(_ctx);
    if (!p)
      return false;
    strongref<T> s(p);
    if (!s)
      return false;
    if (s && s->_initnvi(data)) {
      _pendingscene = s;
      return true;
    }
    return false;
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