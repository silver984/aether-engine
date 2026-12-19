/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "weak.h"

namespace aeth {

template <typename T>
class thisref {
  template <typename>
  friend class sref;
  template <typename>
  friend class wref;

 public:
  using aeth_thisref = void;

  thisref(thisref const&) {}
  thisref(thisref&&) {}
  thisref& operator=(thisref const&) {}
  thisref& operator=(thisref&&) {}

 protected:
  thisref()          = default;
  virtual ~thisref() = default;

  sref<T> _sthis() const {
    return _w.get();
  }

  wref<T> _wthis() const {
    return _w;
  }

 private:
  /* its important this only gets called once. */
  void _initthisref(sref<T> const& s) {
    _w = s;
  }

  wref<T> mutable _w;
};

} /* namespace aether */