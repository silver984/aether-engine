/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "strong.h"
#include "unique.h"

namespace aeth {

struct refcast final {
  refcast() = delete;

  template <typename To, typename From>
  static sref<To> stat_scast(sref<From> const& r) {
    sref<To> o;
    o._ptr = static_cast<To*>(r._ptr);
    o._blk = r._blk;
    o._retain();
    return o;
  }

  template <typename To, typename From>
  static sref<To> dyn_scast(sref<From> const& r) {
    To* ptr = dynamic_cast<To*>(r._ptr);
    if (!ptr)
      return nullptr;
    sref<To> o;
    o._ptr = ptr;
    o._blk = r._blk;
    o._retain();
    return o;
  }

  template <typename To, typename From>
  static uref<To> stat_ucast(uref<From> r) {
    uref<To> o;
    o._ptr = static_cast<To*>(std::exchange(r._ptr, nullptr));
    o._blk = std::exchange(r._blk, nullptr);
    return o;
  }

  template <typename To, typename From>
  static uref<To> dyn_ucast(uref<From> r) {
    To* ptr = dynamic_cast<To*>(r._ptr);
    if (!ptr)
      return nullptr;
    uref<To> o;
    o._ptr = ptr;
    r._ptr = nullptr;
    o._blk = std::exchange(r._blk, nullptr);
    return o;
  }
};

template <typename From, typename To>
concept statcast = requires(From&& f) { static_cast<To>(std::forward_like<From>(f)); };

template <typename To, typename From>
  requires statcast<From*, To*>
static sref<To> stat_scast(sref<From> const& r) {
  return refcast::stat_scast<To>(r);
}

template <typename To, typename From>
static sref<To> dyn_scast(sref<From> const& r) {
  return refcast::dyn_scast<To>(r);
}

template <typename To, typename From>
  requires statcast<From*, To*>
static uref<To> stat_ucast(uref<From> r) {
  return refcast::stat_ucast<To>(std::move(r));
}

template <typename To, typename From>
static uref<To> dyn_ucast(uref<From> r) {
  return refcast::dyn_ucast<To>(std::move(r));
}

} /* namespace aether */