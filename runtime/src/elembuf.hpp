/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_ELEMBUF_HPP__
#define __AETHER_ELEMBUF_HPP__

#include "primtypes.hpp"

#include <span>

namespace aether {

enum class elembufusg : u32 {
  streamdraw = 0x88E0,
  streamrd   = 0x88E1,
  streamcpy  = 0x88E2,
  staticdraw = 0x88E4,
  staticrd   = 0x88E5,
  staticcpy  = 0x88E6,
  dyndraw    = 0x88E8,
  dynrd      = 0x88E9,
  dyncpy     = 0x88EA,
};

class elembuf final {
 public:
  elembuf() {}

  elembuf(elembuf const&) = delete;

  elembuf(elembuf&& o) {
    _mov(o);
  }

  ~elembuf() {
    release();
  }

  elembuf& operator=(elembuf const&) = delete;

  elembuf& operator=(elembuf&& o) {
    return _mov(o);
  }

  static elembuf gen();

  bool upload(std::span<u32 const> idxs, elembufusg usg);

  bool bind();
  bool unbind();

  bool release();

  bool valid() const {
    return _id != 0;
  }

  u32 id() const {
    return _id;
  }

 private:
  static u32 _cur();
  elembuf&   _mov(elembuf& o);

  u32 _id{};
  u32 _prev{};
};

}

#endif