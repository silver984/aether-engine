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
class strongref final {
  template <typename>
  friend class strongref;
  template <typename>
  friend class weakref;
  friend class refcast;

 public:
  strongref() = default;
  strongref(std::nullptr_t) {}

  /* caller is responsible for raw ptr allocation. */
  /* constructor may fail to allocate the block, check using the boolean operator. */
  explicit strongref(T* ptr) {
    AETH_ASSERTNULL(ptr);
    _block = mem::alloc<strongrefblock<T>>(ptr);
    if (_block) {
      _ptr                = ptr;
      _block->strongcount = 1;
      _block->weakcount   = 1; // implicit count
      if constexpr (requires { typename T::aeth_thisref; })
        ptr->_initthisref(*this);
    }
  }

  strongref(strongref const& ref)
    : _ptr(ref._ptr)
    , _block(ref._block) {
    _retain();
  }

  template <std::derived_from<T> U>
  strongref(strongref<U> const& ref)
    : _ptr(static_cast<T*>(ref._ptr))
    , _block(ref._block) {
    _retain();
  }

  strongref(strongref&& ref)
    : _ptr(std::exchange(ref._ptr, nullptr))
    , _block(std::exchange(ref._block, nullptr)) {}

  template <std::derived_from<T> U>
  strongref(strongref<U>&& ref)
    : _ptr(static_cast<T*>(std::exchange(ref._ptr, nullptr)))
    , _block(std::exchange(ref._block, nullptr)) {}

  ~strongref() {
    release();
  }

  void release() {
    if (!_block)
      return;
    _ptr                      = nullptr;
    countedrefblock* oldblock = std::exchange(_block, nullptr);
    if (--oldblock->strongcount == 0) {
      oldblock->freeptr();
      if (--oldblock->weakcount == 0)
        oldblock->freeself();
    }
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

  std::uint32_t strongcount() const {
    return _block ? _block->strongcount : 0;
  }

  std::uint32_t weakcount() const {
    return _block ? (_block->weakcount - 1) : 0;
  }

  explicit operator bool() const {
    return get() != nullptr;
  }

  strongref& operator=(strongref const& ref) {
    if (this != &ref)
      return _copy(ref);
    return *this;
  }

  template <std::derived_from<T> U>
  strongref& operator=(strongref<U> const& ref) {
    return _copy(ref);
  }

  strongref& operator=(strongref&& ref) {
    if (this != &ref)
      return _move(ref);
    return *this;
  }

  template <std::derived_from<T> U>
  strongref& operator=(strongref<U>&& ref) {
    return _move(ref);
  }

  bool operator==(std::nullptr_t) const {
    return get() == nullptr;
  }

  bool operator!=(std::nullptr_t) const {
    return !(*this == nullptr);
  }

  template <std::derived_from<T> U>
  bool operator==(strongref<U> const& ref) const {
    return get() == ref.get();
  }

  template <std::derived_from<T> U>
  bool operator!=(strongref<U> const& ref) const {
    return !(*this == ref);
  }

 private:
  void _retain() {
    if (_block)
      ++_block->strongcount;
  }

  template <std::derived_from<T> U>
  strongref& _copy(strongref<U> const& ref) {
    release();
    _ptr   = static_cast<T*>(ref._ptr);
    _block = ref._block;
    _retain();
    return *this;
  }

  template <std::derived_from<T> U>
  strongref& _move(strongref<U>& ref) {
    release();
    _ptr   = static_cast<T*>(std::exchange(ref._ptr, nullptr));
    _block = std::exchange(ref._block, nullptr);
    return *this;
  }

  T*               _ptr   = nullptr;
  countedrefblock* _block = nullptr;
};

} /* namespace aether */