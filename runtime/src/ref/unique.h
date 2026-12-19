/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "../assert.h"
#include "../mem.h"
#include "block.h"

#include <concepts>
#include <cstddef>
#include <utility>

namespace aeth {

template <typename T>
class uniqueref final {
  template <typename>
  friend class uniqueref;
  friend class refcast;

 public:
  uniqueref() = default;
  uniqueref(std::nullptr_t) {}
  uniqueref(uniqueref const&) = delete;

  /* caller is responsible for raw ptr allocation. */
  /* constructor may fail to allocate the block, check using the boolean operator. */
  explicit uniqueref(T* ptr) {
    AETH_ASSERTNULL(ptr);
    _block = mem::alloc<uniquerefblock<T>>(ptr);
    if (_block)
      _ptr = ptr;
  }

  uniqueref(uniqueref&& ref)
    : _ptr(std::exchange(ref._ptr, nullptr))
    , _block(std::exchange(ref._block, nullptr)) {}

  template <std::derived_from<T> U>
  uniqueref(uniqueref<U>&& ref)
    : _ptr(static_cast<T*>(std::exchange(ref._ptr, nullptr)))
    , _block(std::exchange(ref._block, nullptr)) {}

  ~uniqueref() {
    release();
  }

  void release() {
    if (!_block)
      return;
    _ptr               = nullptr;
    refblock* oldblock = std::exchange(_block, nullptr);
    oldblock->freeptr();
    oldblock->freeself();
  }

  T* get() const {
    return _ptr;
  }

  T* operator->() const {
    return get();
  }

  T& operator*() const {
    return *get();
  }

  explicit operator bool() const {
    return get() != nullptr;
  }

  uniqueref& operator=(uniqueref const&) = delete;

  uniqueref& operator=(uniqueref&& ref) {
    if (this != &ref)
      return _move(ref);
    return *this;
  }

  template <std::derived_from<T> U>
  uniqueref& operator=(uniqueref<U>&& ref) {
    return _move(ref);
  }

  bool operator==(std::nullptr_t) const {
    return get() == nullptr;
  }

  bool operator!=(std::nullptr_t) const {
    return !(*this == nullptr);
  }

  template <std::derived_from<T> U>
  bool operator==(uniqueref<U> const& ref) const {
    return get() == ref.get();
  }

  template <std::derived_from<T> U>
  bool operator!=(uniqueref<U> const& ref) const {
    return !(*this == ref);
  }

 private:
  template <std::derived_from<T> U>
  uniqueref& _move(uniqueref<U>& ref) {
    release();
    _ptr   = static_cast<T*>(std::exchange(ref._ptr, nullptr));
    _block = std::exchange(ref._block, nullptr);
    return *this;
  }

  T*        _ptr   = nullptr;
  refblock* _block = nullptr;
};

} /* namespace aether */