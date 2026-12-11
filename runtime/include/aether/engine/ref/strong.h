// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_ENGINE_REF_STRONG_H__
#define __AETHER_ENGINE_REF_STRONG_H__

#include <aether/engine/mem.h>
#include <aether/engine/ref/block.h>
#include <aether/macros.h>

#include <concepts>
#include <cstddef>
#include <utility>

namespace aether {

template <typename val_t>
class strong_ref final {
  template <typename>
  friend class strong_ref;

  template <typename>
  friend class weak_ref;

  friend class ref_cast;

 public:
  strong_ref() = default;
  strong_ref(std::nullptr_t) {}

  /// @note caller is responsible for raw ptr allocation
  /// @warning constructor may fail to allocate the block, check using the boolean operator
  explicit strong_ref(val_t* ptr) {
    AETH_ASSERT_NULL(ptr);
    block_ = mem::alloc<strong_ref_block<val_t>>(ptr);

    if (!block_) {
      return;
    }

    ptr_                 = ptr;
    block_->strong_count = 1;
    block_->weak_count   = 1; // implicit count

    if constexpr (requires { typename val_t::aether_self_ref_t; }) {
      ptr->set_weak_self_ref(*this);
    }
  }

  strong_ref(strong_ref const& ref)
    : ptr_(ref.ptr_)
    , block_(ref.block_) {
    increment_strong_count();
  }

  template <std::derived_from<val_t> derived_val_t>
  strong_ref(strong_ref<derived_val_t> const& ref)
    : ptr_(static_cast<val_t*>(ref.ptr_))
    , block_(ref.block_) {
    increment_strong_count();
  }

  strong_ref(strong_ref&& ref)
    : ptr_(std::exchange(ref.ptr_, nullptr))
    , block_(std::exchange(ref.block_, nullptr)) {}

  template <std::derived_from<val_t> derived_val_t>
  strong_ref(strong_ref<derived_val_t>&& ref)
    : ptr_(static_cast<val_t*>(std::exchange(ref.ptr_, nullptr)))
    , block_(std::exchange(ref.block_, nullptr)) {}

  ~strong_ref() { release(); }

  void release() {
    if (!block_) {
      return;
    }

    ptr_                         = nullptr;
    counted_ref_block* old_block = std::exchange(block_, nullptr);

    if (--old_block->strong_count != 0) {
      return;
    }

    old_block->release_ptr();

    if (--old_block->weak_count == 0) {
      old_block->release_self();
    }
  }

  val_t* get() const { return ptr_; }
  val_t* operator->() const { return get(); }
  val_t& operator*() const { return *get(); }

  std::uint32_t strong_count() const { return block_ ? block_->strong_count : 0; }
  std::uint32_t weak_count() const { return block_ ? (block_->weak_count - 1) : 0; }

  explicit operator bool() const { return get() != nullptr; }

  strong_ref& operator=(strong_ref const& ref) {
    if (this != &ref) {
      return copy(ref);
    }
    return *this;
  }

  template <std::derived_from<val_t> derived_val_t>
  strong_ref& operator=(strong_ref<derived_val_t> const& ref) {
    return copy(ref);
  }

  strong_ref& operator=(strong_ref&& ref) {
    if (this != &ref) {
      return move(ref);
    }
    return *this;
  }

  template <std::derived_from<val_t> derived_val_t>
  strong_ref& operator=(strong_ref<derived_val_t>&& ref) {
    return move(ref);
  }

  bool operator==(std::nullptr_t) const { return get() == nullptr; }
  bool operator!=(std::nullptr_t) const { return !(*this == nullptr); }

  template <std::derived_from<val_t> derived_val_t>
  bool operator==(strong_ref<derived_val_t> const& ref) const {
    return get() == ref.get();
  }

  template <std::derived_from<val_t> derived_val_t>
  bool operator!=(strong_ref<derived_val_t> const& ref) const {
    return !(*this == ref);
  }

 private:
  void increment_strong_count() {
    if (block_) {
      ++block_->strong_count;
    }
  }

  template <std::derived_from<val_t> derived_val_t>
  strong_ref& copy(strong_ref<derived_val_t> const& ref) {
    release();
    ptr_   = static_cast<val_t*>(ref.ptr_);
    block_ = ref.block_;
    increment_strong_count();
    return *this;
  }

  template <std::derived_from<val_t> derived_val_t>
  strong_ref& move(strong_ref<derived_val_t>& ref) {
    release();
    ptr_   = static_cast<val_t*>(std::exchange(ref.ptr_, nullptr));
    block_ = std::exchange(ref.block_, nullptr);
    return *this;
  }

  val_t*             ptr_   = nullptr;
  counted_ref_block* block_ = nullptr;
};

} // namespace aether

#endif // __AETHER_ENGINE_REF_STRONG_H__