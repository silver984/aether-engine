// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include <cstddef>
#include <utility>

namespace aether {

class mem final {
 public:
  mem() = delete;

  template <typename val_t, typename... args_t>
  static val_t* alloc(args_t&&... args) {
    val_t* out = new val_t(std::forward<args_t>(args)...);
    if (out) {
      size_t size = sizeof(val_t);
      _heap_size += size;
      _total_heap_size += size;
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
    _heap_size -= sizeof(val_t);
  }

  static size_t heap_size() { return _heap_size; }
  static size_t total_heap_size() { return _total_heap_size; }

 private:
  static inline size_t _heap_size;
  static inline size_t _total_heap_size;
};

} // namespace aether