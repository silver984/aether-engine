/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_SHADER_HPP__
#define __AETHER_SHADER_HPP__

#include "int.hpp"

#include <string_view>

namespace aether {

constexpr std::string_view vertexshadersrc = R"(
#version 330 core

uniform mat3 uproj;

layout(location = 0) in vec2 apos;
layout(location = 1) in vec2 atexuv;
layout(location = 2) in vec4 acolor;

out vec2 vtxtexuv;
out vec4 vtxcolor;

void main() {
  vec3 pos = uproj * vec3(apos, 1.0);
  gl_Position = vec4(pos.xy, 0.0, 1.0);
  vtxtexuv = atexuv;
  vtxcolor = acolor;
}
)";

constexpr std::string_view fragshadersrc = R"(
#version 330 core

uniform sampler2D usampler;

in vec2 vtxtexuv;
in vec4 vtxcolor;

out vec4 fragcolor;

void main() {
  fragcolor = texture(usampler, vtxtexuv) * vtxcolor;
}
)";

class shader final {
 public:
  shader() {}
  shader(shader const&) = delete;
  shader(shader&& o);

  ~shader();

  shader& operator=(shader const&) = delete;
  shader& operator=(shader&& o);

  static shader create(u32 type);

  void set(std::string_view s);

  bool compile();

  void release();

 private:
  shader& _mov(shader& o);

  u32 _id{};

  friend class shaderprog;
};

}

#endif