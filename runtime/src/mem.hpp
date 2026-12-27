/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_MEM_HPP__
#define __AETHER_MEM_HPP__

#include "primtypes.hpp"

#include <utility>

namespace aether {

class mem final {
 public:
  mem() = delete;

  template <typename T, typename... Args>
  static T* alloc(Args&&... args) {
    T* out = new T(std::forward<Args>(args)...);
    if (out) {
      u64 size = sizeof(T);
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

  static u64 heapsize() {
    return _heapsize;
  }

  static u64 totalheapsize() {
    return _totalheapsize;
  }

 private:
  static inline u64 _heapsize;
  static inline u64 _totalheapsize;
};

}

#endif