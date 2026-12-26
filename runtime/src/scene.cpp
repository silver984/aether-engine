/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "scene.hpp"

namespace aether {

bool scene::_init(void* data) {
  _root = node::create(_ctx);
  if (!_root)
    return false;
  _root->_scene = this->_weakthis();
  return true;
}

void scene::_update(float dt) {
  _root->_update(dt);
}

void scene::_draw() {
  _root->_draw();
}

}