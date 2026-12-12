// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include "block.h"
#include "strong.h"

#include <utility>

namespace aether {

template <typename val_t>
class weak_ref final {
  template <typename>
  friend class self_ref;

 public:
  weak_ref() = default;
  weak_ref(std::nullptr_t) {}

  weak_ref(weak_ref const& ref)
    : _ptr(ref._ptr)
    , _block(ref._block) {
    _increment_weak_count();
  }

  weak_ref(weak_ref&& ref) {
    _ptr   = std::exchange(ref._ptr, nullptr);
    _block = std::exchange(ref._block, nullptr);
  }

  weak_ref(strong_ref<val_t> const& ref)
    : _ptr(ref._ptr)
    , _block(ref._block) {
    _increment_weak_count();
  }

  template <std::derived_from<val_t> derived_val_t>
  weak_ref(strong_ref<derived_val_t> const& ref)
    : _ptr(static_cast<val_t*>(ref._ptr))
    , _block(ref._block) {
    _increment_weak_count();
  }

  ~weak_ref() { detach(); }

  void detach() {
    if (!_block) {
      return;
    }

    counted_ref_block* old_block = std::exchange(_block, nullptr);
    _ptr                         = nullptr;

    if (--old_block->weak_count == 0 && old_block->strong_count == 0) {
      old_block->release_self();
    }
  }

  strong_ref<val_t> construct() const {
    if (is_expired()) {
      return nullptr;
    }
    strong_ref<val_t> out;
    out._ptr   = _ptr;
    out._block = _block;
    out._increment_strong_count();
    return out;
  }

  bool is_expired() const { return _block == nullptr || _block->strong_count == 0; }

  weak_ref& operator=(weak_ref const& ref) {
    if (this == &ref) {
      return *this;
    }
    detach();
    return _copy(ref._ptr, ref._block);
  }

  weak_ref& operator=(weak_ref&& ref) {
    if (this == &ref) {
      return *this;
    }
    detach();
    _ptr   = std::exchange(ref._ptr, nullptr);
    _block = std::exchange(ref._block, nullptr);
    return *this;
  }

  weak_ref& operator=(strong_ref<val_t> const& ref) {
    detach();
    return _copy(ref._ptr, ref._block);
  }

  template <std::derived_from<val_t> derived_val_t>
  weak_ref& operator=(strong_ref<derived_val_t> const& ref) {
    detach();
    return _copy(static_cast<val_t*>(ref._ptr), ref._block);
  }

 private:
  void _increment_weak_count() {
    if (_block) {
      ++_block->weak_count;
    }
  }

  weak_ref& _copy(val_t* p, counted_ref_block* b) {
    _ptr   = p;
    _block = b;
    _increment_weak_count();
    return *this;
  }

  val_t*             _ptr   = nullptr;
  counted_ref_block* _block = nullptr;
};

} // namespace aether