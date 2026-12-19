/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "weak.h"

namespace aeth {

template <typename T>
class thisref {
  template <typename>
  friend class strongref;
  template <typename>
  friend class weakref;

 public:
  using aeth_thisref = void;

  thisref(thisref const&) {}
  thisref(thisref&&) {}
  thisref& operator=(thisref const&) {}
  thisref& operator=(thisref&&) {}

 protected:
  thisref()          = default;
  virtual ~thisref() = default;

  strongref<T> _strongthis() const {
    return _weak.construct();
  }

  weakref<T> _weakthis() const {
    return _weak;
  }

 private:
  /* its important this only gets called once. */
  void _initthisref(strongref<T> const& val) {
    _weak = val;
  }

  weakref<T> mutable _weak;
};

} /* namespace aether */