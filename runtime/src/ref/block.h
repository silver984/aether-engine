/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "../mem.h"

#include <cstdint>

namespace aeth {

struct refblock {
  virtual void freeptr()  = 0;
  virtual void freeself() = 0;
};

struct countedrefblock : refblock {
  uint32_t strongcount;
  uint32_t weakcount;
};

template <typename ValueType>
struct strongrefblock final : countedrefblock {
  explicit strongrefblock(ValueType* p)
    : ptr(p) {}

  void freeptr() override {
    mem::free(ptr);
    ptr = nullptr;
  }

  void freeself() override {
    mem::free(this);
  }

  ValueType* ptr;
};

template <typename ValueType>
struct uniquerefblock final : refblock {
  explicit uniquerefblock(ValueType* p)
    : ptr(p) {}

  void freeptr() override {
    mem::free(ptr);
    ptr = nullptr;
  }

  void freeself() override {
    mem::free(this);
  }

  ValueType* ptr;
};

} /* namespace aether */