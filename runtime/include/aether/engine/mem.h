// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_ENGINE_MEM_H_
#define AETHER_ENGINE_MEM_H_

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
      std::size_t size = sizeof(T);
      heap_size_ += size;
      total_heap_size_ += size;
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
    heap_size_ -= sizeof(T);
  }

  static std::size_t heap_size() { return heap_size_; }
  static std::size_t total_heap_size() { return total_heap_size_; }

 private:
  static inline std::size_t heap_size_;
  static inline std::size_t total_heap_size_;
};

} // namespace aether

#endif // AETHER_ENGINE_MEM_H_