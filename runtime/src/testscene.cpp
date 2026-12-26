/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "testscene.hpp"
#include "logsys.hpp"

namespace aether {

bool testscene::_init(void* data) {
  if (!scene::_init(data))
    return false;
  logsys* l = this->_ctx->logger;
  l->info("wsp");
  return true;
}

}