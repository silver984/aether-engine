/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_CONTEXT_HPP__
#define __AETHER_CONTEXT_HPP__

namespace aether {

class logsys;
class windowsys;
class renderersys;
class scenesys;

struct context final {
  logsys*      log;
  windowsys*   window;
  renderersys* renderer;
  scenesys*    scene;
};

}

#endif