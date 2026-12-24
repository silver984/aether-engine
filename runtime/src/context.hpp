/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_CONTEXT_HPP__
#define __AETHER_CONTEXT_HPP__

#include "logsys.hpp"
#include "rendersys.hpp"
#include "windowsys.hpp"

namespace aether {

struct context final {
  logsys*    logger;
  windowsys* window;
  rendersys* renderer;
};

}

#endif