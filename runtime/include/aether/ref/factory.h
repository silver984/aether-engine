// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_REF_FACTORY_H_
#define AETHER_REF_FACTORY_H_

#include "strong.h"
#include "unique.h"

namespace aether {

struct ref_factory final {
  ref_factory() = delete;

  template <typename T, typename... Args>
  [[nodiscard]] static strong_ref<T> create_strong_ref(Args&&... args) {
    return strong_ref<T>(new T(std::forward<Args>(args)...));
  }

  template <typename T, typename... Args>
  [[nodiscard]] static unique_ref<T> create_unique_ref(Args&&... args) {
    return unique_ref<T>(new T(std::forward<Args>(args)...));
  }

  template <typename T, typename U>
    requires std::is_base_of_v<U, T>
  [[nodiscard]] static strong_ref<T> dynamic_strong_cast(strong_ref<U> const& other) {
    T* ptr = dynamic_cast<T*>(other.ptr_);

    if (!ptr) {
      return nullptr;
    }

    strong_ref<T> out;
    out.ptr_   = ptr;
    out.block_ = other.block_;
    out.increment_strong_count();

    return out;
  }
};

template <typename T, typename... Args>
[[nodiscard]] strong_ref<T> create_strong_ref(Args&&... args) {
  return ref_factory::create_strong_ref<T>(std::forward<Args>(args)...);
}

template <typename T, typename... Args>
[[nodiscard]] unique_ref<T> create_unique_ref(Args&&... args) {
  return ref_factory::create_unique_ref<T>(std::forward<Args>(args)...);
}

template <typename T, typename U>
[[nodiscard]] strong_ref<T> dynamic_strong_cast(strong_ref<U> const& other) {
  return ref_factory::create_unique_ref<T>(other);
}

} // namespace aether

#endif // AETHER_REF_FACTORY_H_