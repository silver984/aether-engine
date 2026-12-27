/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_REFBLOCK_HPP__
#define __AETHER_REFBLOCK_HPP__

#include "mem.hpp"
#include "primtypes.hpp"

namespace aether {

struct refblock {
  virtual void freeptr()  = 0;
  virtual void freeself() = 0;
};

struct countedrefblock : refblock {
  u64 strongcount;
  u64 weakcount;
};

template <typename ValType>
struct strongrefblock final : countedrefblock {
  explicit strongrefblock(ValType* p)
    : ptr(p) {}

  void freeptr() override {
    mem::free(ptr);
    ptr = nullptr;
  }

  void freeself() override {
    mem::free(this);
  }

  ValType* ptr;
};

template <typename ValType>
struct uniqrefblock final : refblock {
  explicit uniqrefblock(ValType* p)
    : ptr(p) {}

  void freeptr() override {
    mem::free(ptr);
    ptr = nullptr;
  }

  void freeself() override {
    mem::free(this);
  }

  ValType* ptr;
};

}

#endif