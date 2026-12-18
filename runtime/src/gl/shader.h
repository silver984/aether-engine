// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include <cstdint>
#include <string_view>

namespace aether {

constexpr std::string_view gl_vertex_shader_src = R"(
#version 330 core
    
uniform mat3 u_proj;
layout(location = 0) in vec2 a_pos;

void main() {
  vec3 pos = u_proj * vec3(a_pos, 1.0);
  gl_Position = vec4(pos.xy, 0.0, 1.0);
}
)";

constexpr std::string_view gl_fragment_shader_src = R"(
#version 330 core

uniform vec4 u_color;
out vec4 o_color;

void main() {
  o_color = u_color;
}
)";

class gl_shader final {
  friend class gl_program;

 public:
  gl_shader() = default;

  gl_shader(gl_shader&& other);
  gl_shader& operator=(gl_shader&& other);

  gl_shader(gl_shader const&)            = delete;
  gl_shader& operator=(gl_shader const&) = delete;

  ~gl_shader();

  static gl_shader create(int type);

  void release();

  void set_source(std::string_view src);
  bool compile();

 private:
  gl_shader& _move(gl_shader& other);

  uint32_t _id = 0;
};

} // namespace aether