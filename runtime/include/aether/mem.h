// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_MEM_H_
#define AETHER_MEM_H_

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
      current_bytes_ += sizeof(T);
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
    current_bytes_ -= sizeof(T);
  }

  static std::size_t current_bytes() { return current_bytes_; }

 private:
  static inline std::size_t current_bytes_;
};

} // namespace aether

#endif // AETHER_MEM_H_