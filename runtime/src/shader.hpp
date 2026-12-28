/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_SHADER_HPP__
#define __AETHER_SHADER_HPP__

#include "primtypes.hpp"

#include <string_view>

namespace aether {

class shader final {
 public:
  shader() {}

  shader(shader const&) = delete;

  shader(shader&& o) {
    _mov(o);
  }

  ~shader() {
    release();
  }

  shader& operator=(shader const&) = delete;

  shader& operator=(shader&& o) {
    return _mov(o);
  }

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