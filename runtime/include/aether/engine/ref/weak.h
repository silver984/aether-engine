// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_ENGINE_REF_WEAK_H__
#define __AETHER_ENGINE_REF_WEAK_H__

#include <aether/engine/ref/block.h>
#include <aether/engine/ref/strong.h>

#include <utility>

namespace aether {

template <typename val_t>
class weak_ref final {
  template <typename>
  friend class self_ref;

 public:
  weak_ref() = default;
  weak_ref(std::nullptr_t) {}

  weak_ref(weak_ref const& ref)
    : ptr_(ref.ptr_)
    , block_(ref.block_) {
    increment_weak_count();
  }

  weak_ref(weak_ref&& ref) {
    ptr_   = std::exchange(ref.ptr_, nullptr);
    block_ = std::exchange(ref.block_, nullptr);
  }

  weak_ref(strong_ref<val_t> const& ref)
    : ptr_(ref.ptr_)
    , block_(ref.block_) {
    increment_weak_count();
  }

  template <std::derived_from<val_t> derived_val_t>
  weak_ref(strong_ref<derived_val_t> const& ref)
    : ptr_(static_cast<val_t*>(ref.ptr_))
    , block_(ref.block_) {
    increment_weak_count();
  }

  ~weak_ref() { detach(); }

  void detach() {
    if (!block_) {
      return;
    }

    counted_ref_block* old_block = std::exchange(block_, nullptr);
    ptr_                         = nullptr;

    if (--old_block->weak_count == 0 && old_block->strong_count == 0) {
      old_block->release_self();
    }
  }

  strong_ref<val_t> construct() const {
    if (is_expired()) {
      return nullptr;
    }
    strong_ref<val_t> out;
    out.ptr_   = ptr_;
    out.block_ = block_;
    out.increment_strong_count();
    return out;
  }

  bool is_expired() const { return block_ == nullptr || block_->strong_count == 0; }

  weak_ref& operator=(weak_ref const& ref) {
    if (this == &ref) {
      return *this;
    }
    detach();
    return copy(ref.ptr_, ref.block_);
  }

  weak_ref& operator=(weak_ref&& ref) {
    if (this == &ref) {
      return *this;
    }
    detach();
    ptr_   = std::exchange(ref.ptr_, nullptr);
    block_ = std::exchange(ref.block_, nullptr);
    return *this;
  }

  weak_ref& operator=(strong_ref<val_t> const& ref) {
    detach();
    return copy(ref.ptr_, ref.block_);
  }

  template <std::derived_from<val_t> derived_val_t>
  weak_ref& operator=(strong_ref<derived_val_t> const& ref) {
    detach();
    return copy(static_cast<val_t*>(ref.ptr_), ref.block_);
  }

 private:
  void increment_weak_count() {
    if (block_) {
      ++block_->weak_count;
    }
  }

  weak_ref& copy(val_t* p, counted_ref_block* b) {
    ptr_   = p;
    block_ = b;
    increment_weak_count();
    return *this;
  }

  val_t*             ptr_   = nullptr;
  counted_ref_block* block_ = nullptr;
};

} // namespace aether

#endif // __AETHER_ENGINE_REF_WEAK_H__