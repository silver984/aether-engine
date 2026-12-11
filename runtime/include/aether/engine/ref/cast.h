// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_ENGINE_REF_CAST_H__
#define __AETHER_ENGINE_REF_CAST_H__

#include <aether/engine/ref/strong.h>
#include <aether/engine/ref/unique.h>

namespace aether {

struct ref_cast final {
  ref_cast() = delete;

  template <typename to_t, typename from_t>
  static strong_ref<to_t> static_strong_cast(strong_ref<from_t> const& ref) {
    strong_ref<to_t> out;
    out.ptr_   = static_cast<to_t*>(ref.ptr_);
    out.block_ = ref.block_;
    out.increment_strong_count();
    return out;
  }

  template <typename to_t, typename from_t>
  static strong_ref<to_t> dynamic_strong_cast(strong_ref<from_t> const& ref) {
    to_t* ptr = dynamic_cast<to_t*>(ref.ptr_);

    if (!ptr) {
      return nullptr;
    }

    strong_ref<to_t> out;
    out.ptr_   = ptr;
    out.block_ = ref.block_;
    out.increment_strong_count();

    return out;
  }

  template <typename to_t, typename from_t>
  static unique_ref<to_t> static_unique_cast(unique_ref<from_t> ref) {
    unique_ref<to_t> out;
    out.ptr_   = static_cast<to_t*>(std::exchange(ref.ptr_, nullptr));
    out.block_ = std::exchange(ref.block_, nullptr);
    return out;
  }

  template <typename to_t, typename from_t>
  static unique_ref<to_t> dynamic_unique_cast(unique_ref<from_t> ref) {
    to_t* ptr = dynamic_cast<to_t*>(ref.ptr_);

    if (!ptr) {
      return nullptr;
    }

    unique_ref<to_t> out;
    out.ptr_   = ptr;
    ref.ptr_   = nullptr;
    out.block_ = std::exchange(ref.block_, nullptr);

    return out;
  }
};

template <typename from_t, typename to_t>
concept statically_castable =
  requires(from_t&& from) { static_cast<to_t>(std::forward_like<from_t>(from)); };

template <typename to_t, typename from_t>
  requires statically_castable<from_t*, to_t*>
static strong_ref<to_t> static_strong_cast(strong_ref<from_t> const& ref) {
  return ref_cast::static_strong_cast<to_t>(ref);
}

template <typename to_t, typename from_t>
static strong_ref<to_t> dynamic_strong_cast(strong_ref<from_t> const& ref) {
  return ref_cast::dynamic_strong_cast<to_t>(ref);
}

template <typename to_t, typename from_t>
  requires statically_castable<from_t*, to_t*>
static unique_ref<to_t> static_unique_cast(unique_ref<from_t> ref) {
  return ref_cast::static_unique_cast<to_t>(std::move(ref));
}

template <typename to_t, typename from_t>
static unique_ref<to_t> dynamic_unique_cast(unique_ref<from_t> ref) {
  return ref_cast::dynamic_unique_cast<to_t>(std::move(ref));
}

} // namespace aether

#endif // __AETHER_ENGINE_REF_CAST_H__