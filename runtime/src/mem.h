// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include <cstddef>
#include <utility>

namespace aether {

class mem final {
 public:
  mem() = delete;

  template <typename ValueType, typename... args_t>
  static ValueType* alloc(args_t&&... args) {
    ValueType* out = new ValueType(std::forward<args_t>(args)...);
    if (out) {
      size_t size = sizeof(ValueType);
      _heap_size += size;
      _total_heap_size += size;
      return out;
    }
    return nullptr;
  }

  template <typename ValueType>
  static void free(ValueType* ptr) {
    if (!ptr) return;
    delete ptr;
    _heap_size -= sizeof(ValueType);
  }

  static size_t heap_size() { return _heap_size; }
  static size_t total_heap_size() { return _total_heap_size; }

 private:
  static inline size_t _heap_size;
  static inline size_t _total_heap_size;
};

} // namespace aether