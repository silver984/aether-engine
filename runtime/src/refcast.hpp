/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_REFCAST_HPP__
#define __AETHER_REFCAST_HPP__

#include "strongref.h"
#include "uniqref.h"

namespace aether {

struct refcast final {
  refcast() = delete;

  template <typename To, typename From>
  static strongref<To> static_strongcast(strongref<From> const& r) {
    strongref<To> o;
    o._ptr = static_cast<To*>(r._ptr);
    o._blk = r._blk;
    o._retain();
    return o;
  }

  template <typename To, typename From>
  static strongref<To> dynamic_strongcast(strongref<From> const& r) {
    To* ptr = dynamic_cast<To*>(r._ptr);
    if (!ptr)
      return nullptr;
    strongref<To> o;
    o._ptr = ptr;
    o._blk = r._blk;
    o._retain();
    return o;
  }

  template <typename To, typename From>
  static uniqref<To> static_uniqcast(uniqref<From> r) {
    uniqref<To> o;
    o._ptr = static_cast<To*>(std::exchange(r._ptr, nullptr));
    o._blk = std::exchange(r._blk, nullptr);
    return o;
  }

  template <typename To, typename From>
  static uniqref<To> dynamic_uniqcast(uniqref<From> r) {
    To* ptr = dynamic_cast<To*>(r._ptr);
    if (!ptr)
      return nullptr;
    uniqref<To> o;
    o._ptr = ptr;
    r._ptr = nullptr;
    o._blk = std::exchange(r._blk, nullptr);
    return o;
  }
};

template <typename From, typename To>
concept static_castable = requires(From&& f) { static_cast<To>(std::forward_like<From>(f)); };

template <typename To, typename From>
  requires static_castable<From*, To*>
strongref<To> static_strongcast(strongref<From> const& r) {
  return refcast::static_strongcast<To>(r);
}

template <typename To, typename From>
strongref<To> dynamic_strongcast(strongref<From> const& r) {
  return refcast::dynamic_strongcast<To>(r);
}

template <typename To, typename From>
  requires static_castable<From*, To*>
uniqref<To> static_uniqcast(uniqref<From> r) {
  return refcast::static_uniqcast<To>(std::move(r));
}

template <typename To, typename From>
uniqref<To> dynamic_uniqcast(uniqref<From> r) {
  return refcast::dynamic_uniqcast<To>(std::move(r));
}

}

#endif