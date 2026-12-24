/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_THISREF_HPP__
#define __AETHER_THISREF_HPP__

#include "weakref.hpp"

namespace aether {

template <typename T>
class thisref {
 public:
  using aether_thisref = void;

  thisref(thisref const&) {}
  thisref(thisref&&) {}
  thisref& operator=(thisref const&) {}
  thisref& operator=(thisref&&) {}

 protected:
  thisref()          = default;
  virtual ~thisref() = default;

  strongref<T> _strongthis() const {
    return _w.get();
  }

  weakref<T> _weakthis() const {
    return _w;
  }

 private:
  /* its important this only gets called once */
  void _storestrongref(strongref<T> const& s) {
    _w = s;
  }

  weakref<T> mutable _w;

  template <typename>
  friend class strongref;
  template <typename>
  friend class weakref;
};

}

#endif