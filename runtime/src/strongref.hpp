/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_STRONGREF_HPP__
#define __AETHER_STRONGREF_HPP__

#include "assert.hpp"
#include "mem.hpp"
#include "refblock.hpp"

#include <concepts>
#include <cstddef>
#include <utility>

namespace aether {

template <typename T>
class strongref final {
 public:
  strongref() = default;
  strongref(std::nullptr_t) {}

  /*
  ** caller is responsible for raw ptr allocation
  ** constructor may fail to allocate the block, check using the boolean operator
  */
  explicit strongref(T* ptr) {
    AETHER_ASSERTNULL(ptr);
    _block = mem::alloc<strongrefblock<T>>(ptr);
    if (_block) {
      _ptr                = ptr;
      _block->strongcount = 1;
      /* implicit count */
      _block->weakcount = 1;
      if constexpr (requires { typename T::aether_thisref; })
        ptr->_storestrongref(*this);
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

  u32 strongcount() const {
    return _block ? _block->strongcount : 0;
  }

  u32 weakcount() const {
    return _block ? (_block->weakcount - 1) : 0;
  }

  explicit operator bool() const {
    return get() != nullptr;
  }

  strongref& operator=(strongref const& ref) {
    if (this != &ref)
      return _cpy(ref);
    return *this;
  }

  template <std::derived_from<T> U>
  strongref& operator=(strongref<U> const& ref) {
    return _cpy(ref);
  }

  strongref& operator=(strongref&& ref) {
    if (this != &ref)
      return _mov(ref);
    return *this;
  }

  template <std::derived_from<T> U>
  strongref& operator=(strongref<U>&& ref) {
    return _mov(ref);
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
  strongref& _cpy(strongref<U> const& ref) {
    release();
    _ptr   = static_cast<T*>(ref._ptr);
    _block = ref._block;
    _retain();
    return *this;
  }

  template <std::derived_from<T> U>
  strongref& _mov(strongref<U>& ref) {
    release();
    _ptr   = static_cast<T*>(std::exchange(ref._ptr, nullptr));
    _block = std::exchange(ref._block, nullptr);
    return *this;
  }

  T*               _ptr   = nullptr;
  countedrefblock* _block = nullptr;

  template <typename>
  friend class strongref;
  template <typename>
  friend class weakref;
  friend class refcast;
};

}

#endif