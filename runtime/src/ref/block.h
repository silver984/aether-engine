// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include "../mem.h"

#include <cstdint>

namespace aether {

struct ref_block {
  virtual void release_ptr()  = 0;
  virtual void release_self() = 0;
};

struct counted_ref_block : ref_block {
  uint32_t strong_count;
  uint32_t weak_count;
};

template <typename ValueType>
struct strong_ref_block final : counted_ref_block {
  explicit strong_ref_block(ValueType* p)
    : ptr(p) {}

  void release_ptr() override {
    mem::free(ptr);
    ptr = nullptr;
  }

  void release_self() override { mem::free(this); }

  ValueType* ptr;
};

template <typename ValueType>
struct unique_ref_block final : ref_block {
  explicit unique_ref_block(ValueType* p)
    : ptr(p) {}

  void release_ptr() override {
    mem::free(ptr);
    ptr = nullptr;
  }

  void release_self() override { mem::free(this); }

  ValueType* ptr;
};

} // namespace aether