/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "testscene.hpp"
#include "logsys.hpp"
#include "node.hpp"
#include "testcomp.hpp"

namespace aether {

bool testscene::_init(void*) {
  if (!scene::_init(nullptr))
    return false;
  logsys* l = this->ctx->log;
  l->info("hello from testscene");
  strongref<node> n = node::create(ctx);
  if (!n)
    return false;
  n->addcomp<testcomp>();
  this->add(n);
  return true;
}

}