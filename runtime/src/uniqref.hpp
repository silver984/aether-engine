/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_UNIQREF_HPP__
#define __AETHER_UNIQREF_HPP__

#include "assert.hpp"
#include "mem.hpp"
#include "refblock.hpp"

#include <concepts>
#include <cstddef>
#include <utility>

namespace aether {

template <typename T>
class uniqref final {
 public:
  uniqref() = default;
  uniqref(std::nullptr_t) {}
  uniqref(uniqref const&) = delete;

  /*
  ** caller is responsible for raw r allocation
  ** constructor may fail to allocate the block, check using the boolean operator
  */
  explicit uniqref(T* ptr) {
    aether_assertnull(ptr);
    _block = mem::alloc<urefblk<T>>(ptr);
    if (_block)
      _ptr = ptr;
  }

  uniqref(uniqref&& r)
    : _ptr(std::exchange(r._ptr, nullptr))
    , _block(std::exchange(r._block, nullptr)) {}

  template <std::derived_from<T> U>
  uniqref(uniqref<U>&& r)
    : _ptr(static_cast<T*>(std::exchange(r._ptr, nullptr)))
    , _block(std::exchange(r._block, nullptr)) {}

  ~uniqref() {
    release();
  }

  void release() {
    if (!_block)
      return;
    _ptr                    = nullptr;
    basicrefblock* oldblock = std::exchange(_block, nullptr);
    oldblock->freeptr();
    oldblock->freeblk();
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

  uniqref& operator=(uniqref const&) = delete;

  uniqref& operator=(uniqref&& r) {
    if (this != &r)
      return _mov(r);
    return *this;
  }

  template <std::derived_from<T> U>
  uniqref& operator=(uniqref<U>&& r) {
    return _mov(r);
  }

  bool operator==(std::nullptr_t) const {
    return get() == nullptr;
  }

  bool operator!=(std::nullptr_t) const {
    return !(*this == nullptr);
  }

  template <std::derived_from<T> U>
  bool operator==(uniqref<U> const& r) const {
    return get() == r.get();
  }

  template <std::derived_from<T> U>
  bool operator!=(uniqref<U> const& r) const {
    return !(*this == r);
  }

 private:
  template <std::derived_from<T> U>
  uniqref& _mov(uniqref<U>& r) {
    release();
    _ptr   = static_cast<T*>(std::exchange(r._ptr, nullptr));
    _block = std::exchange(r._block, nullptr);
    return *this;
  }

  T*             _ptr   = nullptr;
  basicrefblock* _block = nullptr;

  template <typename>
  friend class uniqref;
  friend class refcast;
};

}

#endif