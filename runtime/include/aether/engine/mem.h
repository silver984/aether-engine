// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_ENGINE_MEM_H__
#define __AETHER_ENGINE_MEM_H__

#include <cstddef>
#include <utility>

namespace aether {

/// @brief simply just a wrapper over `new` and `delete` so we can track out own allocations
class mem final {
 public:
  mem() = delete;

  template <typename val_t, typename... args_t>
  static val_t* alloc(args_t&&... args) {
    val_t* out = new val_t(std::forward<args_t>(args)...);
    if (out) {
      std::size_t size = sizeof(val_t);
      heap_size_ += size;
      total_heap_size_ += size;
      return out;
    }
    return nullptr;
  }

  template <typename val_t>
  static void free(val_t* ptr) {
    if (!ptr) {
      return;
    }
    delete ptr;
    heap_size_ -= sizeof(val_t);
  }

  static std::size_t heap_size() { return heap_size_; }
  static std::size_t total_heap_size() { return total_heap_size_; }

 private:
  static inline std::size_t heap_size_;
  static inline std::size_t total_heap_size_;
};

} // namespace aether

#endif // __AETHER_ENGINE_MEM_H__