// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_REF_UNIQUE_H_
#define AETHER_REF_UNIQUE_H_

#include "../macros.h"
#include "block.h"

#include <concepts>
#include <cstddef>
#include <utility>

namespace aether {

struct ref_factory;

template <typename T>
class unique_ref final {
  friend class ref_factory;

  template <typename>
  friend class unique_ref;

 public:
  unique_ref() = default;
  unique_ref(std::nullptr_t) {}
  unique_ref(unique_ref const&) = delete;

  template <typename... Args>
  explicit unique_ref(Args&&... args) {
    construct(new T(std::forward<Args>(args)...));
  }

  explicit unique_ref(T* ptr) { construct(ptr); }

  unique_ref(unique_ref&& ref)
    : block_(std::exchange(ref.block_, nullptr)) {}

  template <std::derived_from<T> U>
  unique_ref(unique_ref<U>&& ref)
    : block_(std::exchange(ref.block_, nullptr)) {}

  ~unique_ref() { release(); }

  void release() {
    if (!block_) {
      return;
    }
    block_->release_ptr();
    block_->release_self();
    block_ = nullptr;
  }

  [[nodiscard]] T* get() const {
    return block_ ? static_cast<unique_ref_block<T>*>(block_)->ptr : nullptr;
  }

  [[nodiscard]] T* operator->() const { return get(); }
  [[nodiscard]] T& operator*() const { return *get(); }

  explicit operator bool() const { return get() != nullptr; }

  unique_ref& operator=(unique_ref const&) = delete;

  unique_ref& operator=(unique_ref&& ref) {
    if (this != &ref) {
      return move(ref);
    }
    return *this;
  }

  template <std::derived_from<T> U>
  unique_ref& operator=(unique_ref<U>&& ref) {
    return move(ref);
  }

  [[nodiscard]] bool operator==(std::nullptr_t) const { return get() == nullptr; }
  [[nodiscard]] bool operator!=(std::nullptr_t) const { return !(*this == nullptr); }

  template <std::derived_from<T> U>
  [[nodiscard]] bool operator==(unique_ref<U> const& ref) const {
    return get() == ref.get();
  }

  template <std::derived_from<T> U>
  [[nodiscard]] bool operator!=(unique_ref<U> const& ref) const {
    return !(*this == ref);
  }

 private:
  void construct(T* ptr) {
    AE_ASSERT_NULLPTR(ptr);
    block_ = new unique_ref_block(ptr);
    AE_ASSERT_NULLPTR(block_);
  }

  template <std::derived_from<T> U_>
  unique_ref& move(unique_ref<U_>& ref) {
    release();
    block_ = std::exchange(ref.block_, nullptr);
    return *this;
  }

  ref_block* block_ = nullptr;
};

} // namespace aether

#endif // AETHER_REF_UNIQUE_H_