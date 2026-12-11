// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_ENGINE_IMGUI_H__
#define __AETHER_ENGINE_IMGUI_H__

#include <aether/engine/math/vec2.h>

#define IMGUI_DEFINE_MATH_OPERATORS
#define IM_VEC2_CLASS_EXTRA                                                                        \
  constexpr ImVec2(aether::vec2<> const& v)                                                        \
    : x(v.x)                                                                                       \
    , y(v.y) {                                                                                     \
  }                                                                                                \
  operator aether::vec2<>() const {                                                                \
    return aether::vec2<>(x, y);                                                                   \
  }

#include <imgui.h>

#endif // __AETHER_ENGINE_IMGUI_H__