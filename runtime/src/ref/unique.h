// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include "../assert.h"
#include "../mem.h"
#include "block.h"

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
    _block = mem::alloc<unique_ref_block<val_t>>(ptr);
    if (_block) {
      _ptr = ptr;
    }
  }

  unique_ref(unique_ref&& ref)
    : _ptr(std::exchange(ref._ptr, nullptr))
    , _block(std::exchange(ref._block, nullptr)) {}

  template <std::derived_from<val_t> derived_val_t>
  unique_ref(unique_ref<derived_val_t>&& ref)
    : _ptr(static_cast<val_t*>(std::exchange(ref._ptr, nullptr)))
    , _block(std::exchange(ref._block, nullptr)) {}

  ~unique_ref() { release(); }

  void release() {
    if (!_block) {
      return;
    }

    _ptr                 = nullptr;
    ref_block* old_block = std::exchange(_block, nullptr);

    old_block->release_ptr();
    old_block->release_self();
  }

  val_t* get() const { return _ptr; }
  val_t* operator->() const { return get(); }
  val_t& operator*() const { return *get(); }

  explicit operator bool() const { return get() != nullptr; }

  unique_ref& operator=(unique_ref const&) = delete;

  unique_ref& operator=(unique_ref&& ref) {
    if (this != &ref) {
      return _move(ref);
    }
    return *this;
  }

  template <std::derived_from<val_t> derived_val_t>
  unique_ref& operator=(unique_ref<derived_val_t>&& ref) {
    return _move(ref);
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
  unique_ref& _move(unique_ref<derived_val_t>& ref) {
    release();
    _ptr   = static_cast<val_t*>(std::exchange(ref._ptr, nullptr));
    _block = std::exchange(ref._block, nullptr);
    return *this;
  }

  val_t*     _ptr   = nullptr;
  ref_block* _block = nullptr;
};

} // namespace aether