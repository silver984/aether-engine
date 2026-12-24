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

  weakref(sref<T> const& r)
    : _ptr(r._ptr)
    , _block(r._block) {
    _retain();
  }

  template <std::derived_from<T> U>
  weakref(sref<U> const& r)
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
    if (--oldblk->wcount == 0 && oldblk->scount == 0)
      oldblk->freeblk();
  }

  sref<T> get() const {
    if (isnull())
      return nullptr;
    sref<T> out;
    out._ptr   = _ptr;
    out._block = _block;
    out._retain();
    return out;
  }

  bool isnull() const {
    return _block == nullptr || _block->scount == 0;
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

  weakref& operator=(sref<T> const& r) {
    detach();
    return _cpy(r._ptr, r._block);
  }

  template <std::derived_from<T> U>
  weakref& operator=(sref<U> const& r) {
    detach();
    return _cpy(static_cast<T*>(r._ptr), r._block);
  }

 private:
  void _retain() {
    if (_block)
      ++_block->wcount;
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