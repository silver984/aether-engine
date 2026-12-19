/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include <cstddef>
#include <utility>

namespace aeth {

class mem final {
 public:
  mem() = delete;

  template <typename T, typename... Args>
  static T* alloc(Args&&... args) {
    T* out = new T(std::forward<Args>(args)...);
    if (out) {
      size_t size = sizeof(T);
      _heapsize += size;
      _totalheapsize += size;
      return out;
    }
    return nullptr;
  }

  template <typename T>
  static void free(T* ptr) {
    if (!ptr)
      return;
    delete ptr;
    _heapsize -= sizeof(T);
  }

  static size_t heapsize() {
    return _heapsize;
  }
  static size_t totalheapsize() {
    return _totalheapsize;
  }

 private:
  static inline size_t _heapsize;
  static inline size_t _totalheapsize;
};

} /* namespace aether */