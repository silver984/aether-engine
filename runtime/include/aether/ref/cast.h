// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_REF_CAST_H_
#define AETHER_REF_CAST_H_

#include <aether/ref/strong.h>
#include <aether/ref/unique.h>

#include <concepts>
#include <utility>

namespace aether {

struct ref_cast final {
  ref_cast() = delete;

  template <typename To, typename From>
    requires std::convertible_to<From*, To*>
  static strong_ref<To> static_strong_cast(strong_ref<From> const& ref) {
    strong_ref<To> out;
    out.ptr_   = static_cast<To*>(ref.ptr_);
    out.block_ = ref.block_;
    out.increment_strong_count();
    return out;
  }

  template <typename To, typename From>
  static strong_ref<To> dynamic_strong_cast(strong_ref<From> const& ref) {
    To* ptr = dynamic_cast<To*>(ref.ptr_);

    if (!ptr) {
      return nullptr;
    }

    strong_ref<To> out;
    out.ptr_   = ptr;
    out.block_ = ref.block_;
    out.increment_strong_count();
    return out;
  }

  template <typename To, typename From>
    requires std::convertible_to<From*, To*>
  static unique_ref<To> static_unique_cast(unique_ref<From> ref) {
    unique_ref<To> out;
    out.ptr_   = static_cast<To*>(std::exchange(ref.ptr_, nullptr));
    out.block_ = std::exchange(ref.block_, nullptr);
    return out;
  }

  template <typename To, typename From>
  static unique_ref<To> dynamic_unique_cast(unique_ref<From> ref) {
    To* ptr = dynamic_cast<To*>(ref.ptr_);

    if (!ptr) {
      return nullptr;
    }

    unique_ref<To> out;
    out.ptr_   = ptr;
    ref.ptr_   = nullptr;
    out.block_ = std::exchange(ref.block_, nullptr);
    return out;
  }
};

template <typename To, typename From>
  requires std::convertible_to<From*, To*>
static strong_ref<To> static_strong_cast(strong_ref<From> const& ref) {
  return ref_cast::static_strong_cast<To>(ref);
}

template <typename To, typename From>
static strong_ref<To> dynamic_strong_cast(strong_ref<From> const& ref) {
  return ref_cast::dynamic_strong_cast<To>(ref);
}

template <typename To, typename From>
  requires std::convertible_to<From*, To*>
static unique_ref<To> static_unique_cast(unique_ref<From> ref) {
  return ref_cast::static_unique_cast<To>(std::move(ref));
}

template <typename To, typename From>
  requires std::convertible_to<From*, To*>
static unique_ref<To> dynamic_unique_cast(unique_ref<From> ref) {
  return ref_cast::dynamic_unique_cast<To>(std::move(ref));
}

} // namespace aether

#endif // AETHER_REF_CAST_H_