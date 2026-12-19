/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "../math/vec2.h"
#include "../math/vec4.h"

namespace aeth {

class glvtxbuffer final {
 public:
 private:
  vec2<> _pos;
  vec4<> _color{1.f};
};

} /* namespace aether */