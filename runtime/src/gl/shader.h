/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include <cstdint>
#include <string_view>

namespace aeth {

constexpr std::string_view glvtxshadersrc = R"(
#version 330 core
uniform mat3 uproj;
layout(location = 0) in vec2 apos;
void main() {
  vec3 pos = uproj * vec3(apos, 1.0);
  gl_Position = vec4(pos.xy, 0.0, 1.0);
}
)";

constexpr std::string_view glfragshadersrc = R"(
#version 330 core
uniform vec4 ucolor;
out vec4 ocolor;
void main() {
  ocolor = ucolor;
}
)";

class glshader final {
  friend class glprog;

 public:
  glshader() = default;

  glshader(glshader&& other);
  glshader& operator=(glshader&& other);

  glshader(glshader const&)            = delete;
  glshader& operator=(glshader const&) = delete;

  ~glshader();

  static glshader create(int type);

  void release();
  void setsource(std::string_view src);
  bool compile();

 private:
  glshader& _move(glshader& other);

  uint32_t _id = 0;
};

} /* namespace aether */