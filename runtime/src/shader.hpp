/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_SHADER_HPP__
#define __AETHER_SHADER_HPP__

#include "primtypes.hpp"

#include <string_view>

namespace aether {

constexpr char const* vertexshadersrc = R"(#version 330 core

uniform mat3 proj;
uniform mat3 model;

layout(location = 0) in vec2 attrpos;
layout(location = 1) in vec2 attrtexuv;
layout(location = 2) in vec4 attrcolor;

out vec2 texuv;
out vec4 color;

void main() {
  vec3 pos = proj * model * vec3(attrpos, 1.0);
  gl_Position = vec4(pos.xy, 0.0, 1.0);
  texuv = attrtexuv;
  color = attrcolor;
})";

constexpr char const* fragshadersrc = R"(#version 330 core

uniform sampler2D sampler;

in vec2 texuv;
in vec4 color;

out vec4 fragcolor;

void main() {
  fragcolor = texture(sampler, texuv) * color;
})";

class shader final {
 public:
  shader() {}
  shader(shader const&) = delete;
  shader(shader&& o);

  ~shader();

  shader& operator=(shader const&) = delete;
  shader& operator=(shader&& o);

  static shader create(u32 type);

  bool set(std::string_view s);
  bool compile();
  bool release();

  bool valid() const {
    return _id != 0;
  }

 private:
  shader& _mov(shader& o);

  u32 _id{};

  friend class shaderprog;
};

}

#endif