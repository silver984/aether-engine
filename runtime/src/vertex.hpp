/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_VERTEX_HPP__
#define __AETHER_VERTEX_HPP__

#include "vectypes.hpp"

namespace aether {

struct vertex final {
  vec2f32 pos;
  vec2f32 texuv;
  vec4f32 color;
};

}

#endif