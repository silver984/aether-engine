/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "scenesys.hpp"
#include "assert.hpp"
#include "testscene.hpp"

namespace aether {

void scenesys::_init(context const* ctx) {
  AETHER_ASSERTNULL(ctx);
  _ctx = ctx;
  switchto<testscene>();
}

void scenesys::_shutdown() {
  _pendingscene.release();
  _curscene.release();
}

void scenesys::_update(float dt) {
  if (_pendingscene)
    /* curscene should release here, enforced by copy operator */
    /* unless referenced somewhere else */
    _curscene = _pendingscene;
  if (_curscene)
    _curscene->_update(dt);
}

void scenesys::_draw() {
  if (_curscene)
    _curscene->_draw();
}

}