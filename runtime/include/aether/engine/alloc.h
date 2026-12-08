// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_ENGINE_ALLOC_
#define AETHER_ENGINE_ALLOC_

#include <cstddef>
#include <utility>

namespace aether {

/// @brief simply just a wrapper over `new` and `delete` so we can track out own allocations
class mem final {
 public:
  mem() = delete;

  template <typename T, typename... Args>
  static T* alloc(Args&&... args) {
    T* out = new T(std::forward<Args>(args)...);
    if (out) {
      collective_byte_count_ += sizeof(T);
      return out;
    }
    return nullptr;
  }

  template <typename T>
  static void free(T* ptr) {
    if (!ptr) {
      return;
    }
    delete ptr;
    collective_byte_count_ -= sizeof(T);
  }

  static std::size_t collective_byte_count() { return collective_byte_count_; }

 private:
  static inline std::size_t collective_byte_count_;
};

} // namespace aether

#endif // AETHER_ENGINE_ALLOC_