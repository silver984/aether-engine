/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "../int.h"
#include "../mem.h"

namespace aeth {

struct refblk {
  virtual void freeptr() = 0;
  virtual void freeblk() = 0;
};

struct countrefblk : refblk {
  u32 scount;
  u32 wcount;
};

template <typename ValType>
struct srefblk final : countrefblk {
  explicit srefblk(ValType* p)
    : ptr(p) {}

  void freeptr() override {
    mem::free(ptr);
    ptr = nullptr;
  }

  void freeblk() override {
    mem::free(this);
  }

  ValType* ptr;
};

template <typename ValType>
struct urefblk final : refblk {
  explicit urefblk(ValType* p)
    : ptr(p) {}

  void freeptr() override {
    mem::free(ptr);
    ptr = nullptr;
  }

  void freeblk() override {
    mem::free(this);
  }

  ValType* ptr;
};

} /* namespace aether */