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

template <typename T>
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
  explicit unique_ref(T* ptr) {
    AETH_ASSERT_NULL(ptr);
    _block = mem::alloc<unique_ref_block<T>>(ptr);
    if (_block) _ptr = ptr;
  }

  unique_ref(unique_ref&& ref)
    : _ptr(std::exchange(ref._ptr, nullptr))
    , _block(std::exchange(ref._block, nullptr)) {}

  template <std::derived_from<T> U>
  unique_ref(unique_ref<U>&& ref)
    : _ptr(static_cast<T*>(std::exchange(ref._ptr, nullptr)))
    , _block(std::exchange(ref._block, nullptr)) {}

  ~unique_ref() { release(); }

  void release() {
    if (!_block) return;

    _ptr                 = nullptr;
    ref_block* old_block = std::exchange(_block, nullptr);

    old_block->release_ptr();
    old_block->release_self();
  }

  T* get() const { return _ptr; }
  T* operator->() const { return get(); }
  T& operator*() const { return *get(); }

  explicit operator bool() const { return get() != nullptr; }

  unique_ref& operator=(unique_ref const&) = delete;

  unique_ref& operator=(unique_ref&& ref) {
    if (this != &ref) return _move(ref);
    return *this;
  }

  template <std::derived_from<T> U>
  unique_ref& operator=(unique_ref<U>&& ref) {
    return _move(ref);
  }

  bool operator==(std::nullptr_t) const { return get() == nullptr; }
  bool operator!=(std::nullptr_t) const { return !(*this == nullptr); }

  template <std::derived_from<T> U>
  bool operator==(unique_ref<U> const& ref) const {
    return get() == ref.get();
  }

  template <std::derived_from<T> U>
  bool operator!=(unique_ref<U> const& ref) const {
    return !(*this == ref);
  }

 private:
  template <std::derived_from<T> U>
  unique_ref& _move(unique_ref<U>& ref) {
    release();
    _ptr   = static_cast<T*>(std::exchange(ref._ptr, nullptr));
    _block = std::exchange(ref._block, nullptr);
    return *this;
  }

  T*         _ptr   = nullptr;
  ref_block* _block = nullptr;
};

} // namespace aether