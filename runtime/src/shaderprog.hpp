/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_SHADERPROG_HPP__
#define __AETHER_SHADERPROG_HPP__

#include "primtypes.hpp"
#include "shader.hpp"

namespace aether {

class shaderprog final {

 public:
  shaderprog() {}
  shaderprog(shaderprog const&) = delete;
  shaderprog(shaderprog&& o);

  ~shaderprog();

  shaderprog& operator=(shaderprog const&) = delete;
  shaderprog& operator=(shaderprog&& o);

  static shaderprog create();

  bool release();

  bool attach(shader const& s);
  bool detach(shader const& s);

  bool use();
  bool cease();

  bool link();

  bool valid() const {
    return _id != 0;
  }

 private:
  shaderprog& _mov(shaderprog& o);
  u32         _cur() const;

  u32 _id{};
  u32 _prevuse{};

  friend class uniform;
};

}

#endif