// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include "strong.h"
#include "unique.h"

namespace aether {

struct ref_cast final {
  ref_cast() = delete;

  template <typename To, typename From>
  static strong_ref<To> static_strong_cast(strong_ref<From> const& ref) {
    strong_ref<To> out;
    out._ptr   = static_cast<To*>(ref._ptr);
    out._block = ref._block;
    out._increment_strong_count();
    return out;
  }

  template <typename To, typename From>
  static strong_ref<To> dynamic_strong_cast(strong_ref<From> const& ref) {
    To* ptr = dynamic_cast<To*>(ref._ptr);
    if (!ptr) return nullptr;

    strong_ref<To> out;
    out._ptr   = ptr;
    out._block = ref._block;
    out._increment_strong_count();

    return out;
  }

  template <typename To, typename From>
  static unique_ref<To> static_unique_cast(unique_ref<From> ref) {
    unique_ref<To> out;
    out._ptr   = static_cast<To*>(std::exchange(ref._ptr, nullptr));
    out._block = std::exchange(ref._block, nullptr);
    return out;
  }

  template <typename To, typename From>
  static unique_ref<To> dynamic_unique_cast(unique_ref<From> ref) {
    To* ptr = dynamic_cast<To*>(ref._ptr);
    if (!ptr) return nullptr;

    unique_ref<To> out;
    out._ptr   = ptr;
    ref._ptr   = nullptr;
    out._block = std::exchange(ref._block, nullptr);

    return out;
  }
};

template <typename From, typename To>
concept statically_castable = requires(From&& from) { static_cast<To>(std::forward_like<From>(from)); };

template <typename To, typename From>
  requires statically_castable<From*, To*>
static strong_ref<To> static_strong_cast(strong_ref<From> const& ref) {
  return ref_cast::static_strong_cast<To>(ref);
}

template <typename To, typename From>
static strong_ref<To> dynamic_strong_cast(strong_ref<From> const& ref) {
  return ref_cast::dynamic_strong_cast<To>(ref);
}

template <typename To, typename From>
  requires statically_castable<From*, To*>
static unique_ref<To> static_unique_cast(unique_ref<From> ref) {
  return ref_cast::static_unique_cast<To>(std::move(ref));
}

template <typename To, typename From>
static unique_ref<To> dynamic_unique_cast(unique_ref<From> ref) {
  return ref_cast::dynamic_unique_cast<To>(std::move(ref));
}

} // namespace aether