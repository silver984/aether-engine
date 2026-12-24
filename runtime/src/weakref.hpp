/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_WEAKREF_HPP__
#define __AETHER_WEAKREF_HPP__

#include "refblock.hpp"
#include "strongref.hpp"

#include <utility>

namespace aether {

template <typename T>
class weakref final {
 public:
  weakref() = default;
  weakref(std::nullptr_t) {}

  weakref(weakref const& r)
    : _ptr(r._ptr)
    , _block(r._block) {
    _retain();
  }

  weakref(weakref&& r) {
    _ptr   = std::exchange(r._ptr, nullptr);
    _block = std::exchange(r._block, nullptr);
  }

  weakref(strongref<T> const& r)
    : _ptr(r._ptr)
    , _block(r._block) {
    _retain();
  }

  template <std::derived_from<T> U>
  weakref(strongref<U> const& r)
    : _ptr(static_cast<T*>(r._ptr))
    , _block(r._block) {
    _retain();
  }

  ~weakref() {
    detach();
  }

  void detach() {
    if (!_block)
      return;
    countedrefblock* oldblk = std::exchange(_block, nullptr);
    _ptr                    = nullptr;
    if (--oldblk->weakcount == 0 && oldblk->strongcount == 0)
      oldblk->freeself();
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

  weakref& operator=(weakref const& r) {
    if (this == &r)
      return *this;
    detach();
    return _cpy(r._ptr, r._block);
  }

  weakref& operator=(weakref&& r) {
    if (this == &r)
      return *this;
    detach();
    _ptr   = std::exchange(r._ptr, nullptr);
    _block = std::exchange(r._block, nullptr);
    return *this;
  }

  weakref& operator=(strongref<T> const& r) {
    detach();
    return _cpy(r._ptr, r._block);
  }

  template <std::derived_from<T> U>
  weakref& operator=(strongref<U> const& r) {
    detach();
    return _cpy(static_cast<T*>(r._ptr), r._block);
  }

 private:
  void _retain() {
    if (_block)
      ++_block->weakcount;
  }

  weakref& _cpy(T* p, countedrefblock* b) {
    _ptr   = p;
    _block = b;
    _retain();
    return *this;
  }

  T*               _ptr   = nullptr;
  countedrefblock* _block = nullptr;

  template <typename>
  friend class thisref;
};

}

#endif