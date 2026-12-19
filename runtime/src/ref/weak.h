/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "block.h"
#include "strong.h"

#include <utility>

namespace aeth {

template <typename T>
class weakref final {
  template <typename>
  friend class thisref;

 public:
  weakref() = default;
  weakref(std::nullptr_t) {}

  weakref(weakref const& ref)
    : _ptr(ref._ptr)
    , _block(ref._block) {
    _retain();
  }

  weakref(weakref&& ref) {
    _ptr   = std::exchange(ref._ptr, nullptr);
    _block = std::exchange(ref._block, nullptr);
  }

  weakref(strongref<T> const& ref)
    : _ptr(ref._ptr)
    , _block(ref._block) {
    _retain();
  }

  template <std::derived_from<T> U>
  weakref(strongref<U> const& ref)
    : _ptr(static_cast<T*>(ref._ptr))
    , _block(ref._block) {
    _retain();
  }

  ~weakref() {
    detach();
  }

  void detach() {
    if (!_block)
      return;
    countedrefblock* oldblock = std::exchange(_block, nullptr);
    _ptr                      = nullptr;
    if (--oldblock->weakcount == 0 && oldblock->strongcount == 0)
      oldblock->freeself();
  }

  strongref<T> get() const {
    if (isnull())
      return nullptr;
    strongref<T> out;
    out._ptr   = _ptr;
    out._block = _block;
    out._retain();
    return out;
  }

  bool isnull() const {
    return _block == nullptr || _block->strongcount == 0;
  }

  weakref& operator=(weakref const& ref) {
    if (this == &ref)
      return *this;
    detach();
    return _copy(ref._ptr, ref._block);
  }

  weakref& operator=(weakref&& ref) {
    if (this == &ref)
      return *this;
    detach();
    _ptr   = std::exchange(ref._ptr, nullptr);
    _block = std::exchange(ref._block, nullptr);
    return *this;
  }

  weakref& operator=(strongref<T> const& ref) {
    detach();
    return _copy(ref._ptr, ref._block);
  }

  template <std::derived_from<T> U>
  weakref& operator=(strongref<U> const& ref) {
    detach();
    return _copy(static_cast<T*>(ref._ptr), ref._block);
  }

 private:
  void _retain() {
    if (_block)
      ++_block->weakcount;
  }

  weakref& _copy(T* p, countedrefblock* b) {
    _ptr   = p;
    _block = b;
    _retain();
    return *this;
  }

  T*               _ptr   = nullptr;
  countedrefblock* _block = nullptr;
};

} /* namespace aether */