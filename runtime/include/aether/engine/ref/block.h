// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_ENGINE_REF_BLOCK__
#define __AETHER_ENGINE_REF_BLOCK__

#include <aether/engine/mem.h>

#include <cstdint>

namespace aether {

struct ref_block {
  virtual void release_ptr()  = 0;
  virtual void release_self() = 0;
};

struct counted_ref_block : ref_block {
  std::uint32_t strong_count;
  std::uint32_t weak_count;
};

template <typename val_t>
struct strong_ref_block final : counted_ref_block {
  explicit strong_ref_block(val_t* p)
    : ptr(p) {}

  void release_ptr() override {
    mem::free(ptr);
    ptr = nullptr;
  }

  void release_self() override { mem::free(this); }

  val_t* ptr;
};

template <typename val_t>
struct unique_ref_block final : ref_block {
  explicit unique_ref_block(val_t* p)
    : ptr(p) {}

  void release_ptr() override {
    mem::free(ptr);
    ptr = nullptr;
  }

  void release_self() override { mem::free(this); }

  val_t* ptr;
};

} // namespace aether

#endif // __AETHER_ENGINE_REF_BLOCK__