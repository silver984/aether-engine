/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "block.h"
#include "strong.h"

#include <utility>

namespace aeth {

template <typename T>
class wref final {
  template <typename>
  friend class thisref;

 public:
  wref() = default;
  wref(std::nullptr_t) {}

  wref(wref const& r)
    : _ptr(r._ptr)
    , _blk(r._blk) {
    _retain();
  }

  wref(wref&& r) {
    _ptr = std::exchange(r._ptr, nullptr);
    _blk = std::exchange(r._blk, nullptr);
  }

  wref(sref<T> const& r)
    : _ptr(r._ptr)
    , _blk(r._blk) {
    _retain();
  }

  template <std::derived_from<T> U>
  wref(sref<U> const& r)
    : _ptr(static_cast<T*>(r._ptr))
    , _blk(r._blk) {
    _retain();
  }

  ~wref() {
    detach();
  }

  void detach() {
    if (!_blk)
      return;
    countrefblk* oldblk = std::exchange(_blk, nullptr);
    _ptr                = nullptr;
    if (--oldblk->wcount == 0 && oldblk->scount == 0)
      oldblk->freeblk();
  }

  sref<T> get() const {
    if (isnull())
      return nullptr;
    sref<T> out;
    out._ptr = _ptr;
    out._blk = _blk;
    out._retain();
    return out;
  }

  bool isnull() const {
    return _blk == nullptr || _blk->scount == 0;
  }

  wref& operator=(wref const& r) {
    if (this == &r)
      return *this;
    detach();
    return _cpy(r._ptr, r._blk);
  }

  wref& operator=(wref&& r) {
    if (this == &r)
      return *this;
    detach();
    _ptr = std::exchange(r._ptr, nullptr);
    _blk = std::exchange(r._blk, nullptr);
    return *this;
  }

  wref& operator=(sref<T> const& r) {
    detach();
    return _cpy(r._ptr, r._blk);
  }

  template <std::derived_from<T> U>
  wref& operator=(sref<U> const& r) {
    detach();
    return _cpy(static_cast<T*>(r._ptr), r._blk);
  }

 private:
  void _retain() {
    if (_blk)
      ++_blk->wcount;
  }

  wref& _cpy(T* p, countrefblk* b) {
    _ptr = p;
    _blk = b;
    _retain();
    return *this;
  }

  T*           _ptr = nullptr;
  countrefblk* _blk = nullptr;
};

} /* namespace aether */