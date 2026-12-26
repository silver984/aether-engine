/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "scenesys.hpp"
#include "assert.hpp"
#include "testscene.hpp"

#include <utility>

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
    /* curscene and pendingscene releases here, enforced by move operator */
    /* although curscene may still exist if referenced somewhere else */
    _curscene = std::move(_pendingscene);
  if (_curscene)
    _curscene->_update(dt);
}

void scenesys::_draw() {
  if (_curscene)
    _curscene->_draw();
}

}