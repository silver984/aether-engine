/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include "strong.h"
#include "unique.h"

namespace aeth {

struct refcast final {
  refcast() = delete;

  template <typename To, typename From>
  static strongref<To> statstrongcast(strongref<From> const& ref) {
    strongref<To> out;
    out._ptr   = static_cast<To*>(ref._ptr);
    out._block = ref._block;
    out._retain();
    return out;
  }

  template <typename To, typename From>
  static strongref<To> dynstrongcast(strongref<From> const& ref) {
    To* ptr = dynamic_cast<To*>(ref._ptr);
    if (!ptr)
      return nullptr;
    strongref<To> out;
    out._ptr   = ptr;
    out._block = ref._block;
    out._retain();
    return out;
  }

  template <typename To, typename From>
  static uniqueref<To> statuniquecast(uniqueref<From> ref) {
    uniqueref<To> out;
    out._ptr   = static_cast<To*>(std::exchange(ref._ptr, nullptr));
    out._block = std::exchange(ref._block, nullptr);
    return out;
  }

  template <typename To, typename From>
  static uniqueref<To> dynuniquecast(uniqueref<From> ref) {
    To* ptr = dynamic_cast<To*>(ref._ptr);
    if (!ptr)
      return nullptr;
    uniqueref<To> out;
    out._ptr   = ptr;
    ref._ptr   = nullptr;
    out._block = std::exchange(ref._block, nullptr);
    return out;
  }
};

template <typename From, typename To>
concept statcast = requires(From&& from) { static_cast<To>(std::forward_like<From>(from)); };

template <typename To, typename From>
  requires statcast<From*, To*>
static strongref<To> statstrongcast(strongref<From> const& ref) {
  return refcast::statstrongcast<To>(ref);
}

template <typename To, typename From>
static strongref<To> dynstrongcast(strongref<From> const& ref) {
  return refcast::dynstrongcast<To>(ref);
}

template <typename To, typename From>
  requires statcast<From*, To*>
static uniqueref<To> statuniquecast(uniqueref<From> ref) {
  return refcast::statuniquecast<To>(std::move(ref));
}

template <typename To, typename From>
static uniqueref<To> dynuniquecast(uniqueref<From> ref) {
  return refcast::dynuniquecast<To>(std::move(ref));
}

} /* namespace aether */