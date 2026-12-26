/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "testscene.hpp"
#include "logsys.hpp"

namespace aether {

bool testscene::_init(void*) {
  if (!scene::_init(nullptr))
    return false;
  logsys* l = this->_ctx->logger;
  l->info("wsp");
  return true;
}

}