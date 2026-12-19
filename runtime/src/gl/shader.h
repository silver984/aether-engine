/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "../int.h"

#include <glad/glad.h>

#include <string_view>

namespace aeth {

constexpr std::string_view gl_vtxshader_src = R"(
#version 330 core
uniform mat3 uproj;
layout(location = 0) in vec2 apos;
void main() {
  vec3 pos = uproj * vec3(apos, 1.0);
  gl_Position = vec4(pos.xy, 0.0, 1.0);
}
)";

constexpr std::string_view gl_fragshader_src = R"(
#version 330 core
uniform vec4 ucolor;
out vec4 ocolor;
void main() {
  ocolor = ucolor;
}
)";

enum class glshadertype : u32 {
  non  = 0,
  vtx  = GL_VERTEX_SHADER,
  geom = GL_GEOMETRY_SHADER,
  frag = GL_FRAGMENT_SHADER
};

class glshader final {
  friend class glprog;

 public:
  glshader() = default;

  glshader(glshader&& o);
  glshader& operator=(glshader&& o);

  glshader(glshader const&)            = delete;
  glshader& operator=(glshader const&) = delete;

  ~glshader();

  static glshader create(glshadertype t);

  void release();
  void src(std::string_view s);
  bool compile();

 private:
  glshader& _mov(glshader& o);

  u32 _id = 0;
};

} /* namespace aether */