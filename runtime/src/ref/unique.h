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
class uref final {
  template <typename>
  friend class uref;
  friend class refcast;

 public:
  uref() = default;
  uref(std::nullptr_t) {}
  uref(uref const&) = delete;

  /* caller is responsible for raw r allocation. */
  /* constructor may fail to allocate the block, check using the boolean operator. */
  explicit uref(T* ptr) {
    AETH_ASSERTNULL(ptr);
    _blk = mem::alloc<urefblk<T>>(ptr);
    if (_blk)
      _ptr = ptr;
  }

  uref(uref&& r)
    : _ptr(std::exchange(r._ptr, nullptr))
    , _blk(std::exchange(r._blk, nullptr)) {}

  template <std::derived_from<T> U>
  uref(uref<U>&& r)
    : _ptr(static_cast<T*>(std::exchange(r._ptr, nullptr)))
    , _blk(std::exchange(r._blk, nullptr)) {}

  ~uref() {
    release();
  }

  void release() {
    if (!_blk)
      return;
    _ptr           = nullptr;
    refblk* oldblk = std::exchange(_blk, nullptr);
    oldblk->freeptr();
    oldblk->freeblk();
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

  uref& operator=(uref const&) = delete;

  uref& operator=(uref&& r) {
    if (this != &r)
      return _mov(r);
    return *this;
  }

  template <std::derived_from<T> U>
  uref& operator=(uref<U>&& r) {
    return _mov(r);
  }

  bool operator==(std::nullptr_t) const {
    return get() == nullptr;
  }

  bool operator!=(std::nullptr_t) const {
    return !(*this == nullptr);
  }

  template <std::derived_from<T> U>
  bool operator==(uref<U> const& r) const {
    return get() == r.get();
  }

  template <std::derived_from<T> U>
  bool operator!=(uref<U> const& r) const {
    return !(*this == r);
  }

 private:
  template <std::derived_from<T> U>
  uref& _mov(uref<U>& r) {
    release();
    _ptr = static_cast<T*>(std::exchange(r._ptr, nullptr));
    _blk = std::exchange(r._blk, nullptr);
    return *this;
  }

  T*      _ptr = nullptr;
  refblk* _blk = nullptr;
};

} /* namespace aether */