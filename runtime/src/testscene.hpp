/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_TESTSCENE_HPP__
#define __AETHER_TESTSCENE_HPP__

#include "scene.hpp"

namespace aether {

class testscene : public scene {
 public:
  using scene::scene;

 protected:
  bool _init(void* data) override;
};

}

#endif