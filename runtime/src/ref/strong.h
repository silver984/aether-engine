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
class sref final {
  template <typename>
  friend class sref;
  template <typename>
  friend class wref;
  friend class refcast;

 public:
  sref() = default;
  sref(std::nullptr_t) {}

  /* caller is responsible for raw ptr allocation. */
  /* constructor may fail to allocate the block, check using the boolean operator. */
  explicit sref(T* ptr) {
    AETH_ASSERTNULL(ptr);
    _blk = mem::alloc<srefblk<T>>(ptr);
    if (_blk) {
      _ptr         = ptr;
      _blk->scount = 1;
      _blk->wcount = 1; // implicit count
      if constexpr (requires { typename T::aeth_thisref; })
        ptr->_initthisref(*this);
    }
  }

  sref(sref const& ref)
    : _ptr(ref._ptr)
    , _blk(ref._blk) {
    _retain();
  }

  template <std::derived_from<T> U>
  sref(sref<U> const& ref)
    : _ptr(static_cast<T*>(ref._ptr))
    , _blk(ref._blk) {
    _retain();
  }

  sref(sref&& ref)
    : _ptr(std::exchange(ref._ptr, nullptr))
    , _blk(std::exchange(ref._blk, nullptr)) {}

  template <std::derived_from<T> U>
  sref(sref<U>&& ref)
    : _ptr(static_cast<T*>(std::exchange(ref._ptr, nullptr)))
    , _blk(std::exchange(ref._blk, nullptr)) {}

  ~sref() {
    release();
  }

  void release() {
    if (!_blk)
      return;
    _ptr                = nullptr;
    countrefblk* oldblk = std::exchange(_blk, nullptr);
    if (--oldblk->scount == 0) {
      oldblk->freeptr();
      if (--oldblk->wcount == 0)
        oldblk->freeblk();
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

  u32 scount() const {
    return _blk ? _blk->scount : 0;
  }

  u32 wcount() const {
    return _blk ? (_blk->wcount - 1) : 0;
  }

  explicit operator bool() const {
    return get() != nullptr;
  }

  sref& operator=(sref const& ref) {
    if (this != &ref)
      return _cpy(ref);
    return *this;
  }

  template <std::derived_from<T> U>
  sref& operator=(sref<U> const& ref) {
    return _cpy(ref);
  }

  sref& operator=(sref&& ref) {
    if (this != &ref)
      return _mov(ref);
    return *this;
  }

  template <std::derived_from<T> U>
  sref& operator=(sref<U>&& ref) {
    return _mov(ref);
  }

  bool operator==(std::nullptr_t) const {
    return get() == nullptr;
  }

  bool operator!=(std::nullptr_t) const {
    return !(*this == nullptr);
  }

  template <std::derived_from<T> U>
  bool operator==(sref<U> const& ref) const {
    return get() == ref.get();
  }

  template <std::derived_from<T> U>
  bool operator!=(sref<U> const& ref) const {
    return !(*this == ref);
  }

 private:
  void _retain() {
    if (_blk)
      ++_blk->scount;
  }

  template <std::derived_from<T> U>
  sref& _cpy(sref<U> const& ref) {
    release();
    _ptr = static_cast<T*>(ref._ptr);
    _blk = ref._blk;
    _retain();
    return *this;
  }

  template <std::derived_from<T> U>
  sref& _mov(sref<U>& ref) {
    release();
    _ptr = static_cast<T*>(std::exchange(ref._ptr, nullptr));
    _blk = std::exchange(ref._blk, nullptr);
    return *this;
  }

  T*           _ptr = nullptr;
  countrefblk* _blk = nullptr;
};

} /* namespace aether */