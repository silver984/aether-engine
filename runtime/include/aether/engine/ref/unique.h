// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_ENGINE_REF_UNIQUE_H__
#define __AETHER_ENGINE_REF_UNIQUE_H__

#include <aether/engine/mem.h>
#include <aether/engine/ref/block.h>
#include <aether/macros.h>

#include <concepts>
#include <cstddef>
#include <utility>

namespace aether {

template <typename val_t>
class unique_ref final {
  template <typename>
  friend class unique_ref;

  friend class ref_cast;

 public:
  unique_ref() = default;
  unique_ref(std::nullptr_t) {}
  unique_ref(unique_ref const&) = delete;

  /// @note caller is responsible for raw ptr allocation
  /// @warning constructor may fail to allocate the block, check using the boolean operator
  explicit unique_ref(val_t* ptr) {
    AETH_ASSERT_NULL(ptr);
    block_ = mem::alloc<unique_ref_block<val_t>>(ptr);
    if (block_) {
      ptr_ = ptr;
    }
  }

  unique_ref(unique_ref&& ref)
    : ptr_(std::exchange(ref.ptr_, nullptr))
    , block_(std::exchange(ref.block_, nullptr)) {}

  template <std::derived_from<val_t> derived_val_t>
  unique_ref(unique_ref<derived_val_t>&& ref)
    : ptr_(static_cast<val_t*>(std::exchange(ref.ptr_, nullptr)))
    , block_(std::exchange(ref.block_, nullptr)) {}

  ~unique_ref() { release(); }

  void release() {
    if (!block_) {
      return;
    }

    ptr_                 = nullptr;
    ref_block* old_block = std::exchange(block_, nullptr);

    old_block->release_ptr();
    old_block->release_self();
  }

  val_t* get() const { return ptr_; }
  val_t* operator->() const { return get(); }
  val_t& operator*() const { return *get(); }

  explicit operator bool() const { return get() != nullptr; }

  unique_ref& operator=(unique_ref const&) = delete;

  unique_ref& operator=(unique_ref&& ref) {
    if (this != &ref) {
      return move(ref);
    }
    return *this;
  }

  template <std::derived_from<val_t> derived_val_t>
  unique_ref& operator=(unique_ref<derived_val_t>&& ref) {
    return move(ref);
  }

  bool operator==(std::nullptr_t) const { return get() == nullptr; }
  bool operator!=(std::nullptr_t) const { return !(*this == nullptr); }

  template <std::derived_from<val_t> derived_val_t>
  bool operator==(unique_ref<derived_val_t> const& ref) const {
    return get() == ref.get();
  }

  template <std::derived_from<val_t> derived_val_t>
  bool operator!=(unique_ref<derived_val_t> const& ref) const {
    return !(*this == ref);
  }

 private:
  template <std::derived_from<val_t> derived_val_t>
  unique_ref& move(unique_ref<derived_val_t>& ref) {
    release();
    ptr_   = static_cast<val_t*>(std::exchange(ref.ptr_, nullptr));
    block_ = std::exchange(ref.block_, nullptr);
    return *this;
  }

  val_t*     ptr_   = nullptr;
  ref_block* block_ = nullptr;
};

} // namespace aether

#endif // __AETHER_ENGINE_REF_UNIQUE_H__