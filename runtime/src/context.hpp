/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_CONTEXT_HPP__
#define __AETHER_CONTEXT_HPP__

namespace aether {

struct context final {
  class logsys*    logger;
  class windowsys* window;
  class rendersys* renderer;
  class scenesys*  scene;
};

}

#endif