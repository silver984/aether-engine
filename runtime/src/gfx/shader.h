// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include <cstdint>
#include <string_view>

namespace aether::gfx {

constexpr std::string_view vertex_shader_src = R"(#version 330 core
layout(location = 0) in vec2 attr_pos;
uniform mat3 uni_proj;
void main() {
	vec3 pos = uni_proj * vec3(attr_pos, 1.0);
	gl_Position = vec4(pos.xy, 0.0, 1.0);
})";

constexpr std::string_view fragment_shader_src = R"(#version 330 core
out vec4 frag_color;
uniform vec4 uni_color;
void main() {
	frag_color = uni_color;
})";

class shader final {
  friend class program;

 public:
  shader() = default;

  shader(shader const&)            = delete;
  shader& operator=(shader const&) = delete;

  ~shader() { release(); }

  void construct(int type);
  void release();

  void set_source(std::string_view src);
  bool compile();

 private:
  uint32_t _id = 0;
};

} // namespace aether::gfx