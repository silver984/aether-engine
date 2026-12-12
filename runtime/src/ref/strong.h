// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include "../assert.h"
#include "../mem.h"
#include "block.h"

#include <concepts>
#include <cstddef>
#include <utility>

namespace aether {

template <typename val_t>
class strong_ref final {
  template <typename>
  friend class strong_ref;

  template <typename>
  friend class weak_ref;

  friend class ref_cast;

 public:
  strong_ref() = default;
  strong_ref(std::nullptr_t) {}

  /// @note caller is responsible for raw ptr allocation
  /// @warning constructor may fail to allocate the block, check using the boolean operator
  explicit strong_ref(val_t* ptr) {
    AETH_ASSERT_NULL(ptr);
    _block = mem::alloc<strong_ref_block<val_t>>(ptr);

    if (!_block) {
      return;
    }

    _ptr                 = ptr;
    _block->strong_count = 1;
    _block->weak_count   = 1; // implicit count

    if constexpr (requires { typename val_t::aether_self_ref_t; }) {
      ptr->_init_self_ref(*this);
    }
  }

  strong_ref(strong_ref const& ref)
    : _ptr(ref._ptr)
    , _block(ref._block) {
    _increment_strong_count();
  }

  template <std::derived_from<val_t> derived_val_t>
  strong_ref(strong_ref<derived_val_t> const& ref)
    : _ptr(static_cast<val_t*>(ref._ptr))
    , _block(ref._block) {
    _increment_strong_count();
  }

  strong_ref(strong_ref&& ref)
    : _ptr(std::exchange(ref._ptr, nullptr))
    , _block(std::exchange(ref._block, nullptr)) {}

  template <std::derived_from<val_t> derived_val_t>
  strong_ref(strong_ref<derived_val_t>&& ref)
    : _ptr(static_cast<val_t*>(std::exchange(ref._ptr, nullptr)))
    , _block(std::exchange(ref._block, nullptr)) {}

  ~strong_ref() { release(); }

  void release() {
    if (!_block) {
      return;
    }

    _ptr                         = nullptr;
    counted_ref_block* old_block = std::exchange(_block, nullptr);

    if (--old_block->strong_count != 0) {
      return;
    }

    old_block->release_ptr();

    if (--old_block->weak_count == 0) {
      old_block->release_self();
    }
  }

  val_t* get() const { return _ptr; }
  val_t* operator->() const { return get(); }
  val_t& operator*() const { return *get(); }

  std::uint32_t strong_count() const { return _block ? _block->strong_count : 0; }
  std::uint32_t weak_count() const { return _block ? (_block->weak_count - 1) : 0; }

  explicit operator bool() const { return get() != nullptr; }

  strong_ref& operator=(strong_ref const& ref) {
    if (this != &ref) {
      return _copy(ref);
    }
    return *this;
  }

  template <std::derived_from<val_t> derived_val_t>
  strong_ref& operator=(strong_ref<derived_val_t> const& ref) {
    return _copy(ref);
  }

  strong_ref& operator=(strong_ref&& ref) {
    if (this != &ref) {
      return _move(ref);
    }
    return *this;
  }

  template <std::derived_from<val_t> derived_val_t>
  strong_ref& operator=(strong_ref<derived_val_t>&& ref) {
    return _move(ref);
  }

  bool operator==(std::nullptr_t) const { return get() == nullptr; }
  bool operator!=(std::nullptr_t) const { return !(*this == nullptr); }

  template <std::derived_from<val_t> derived_val_t>
  bool operator==(strong_ref<derived_val_t> const& ref) const {
    return get() == ref.get();
  }

  template <std::derived_from<val_t> derived_val_t>
  bool operator!=(strong_ref<derived_val_t> const& ref) const {
    return !(*this == ref);
  }

 private:
  void _increment_strong_count() {
    if (_block) {
      ++_block->strong_count;
    }
  }

  template <std::derived_from<val_t> derived_val_t>
  strong_ref& _copy(strong_ref<derived_val_t> const& ref) {
    release();
    _ptr   = static_cast<val_t*>(ref._ptr);
    _block = ref._block;
    _increment_strong_count();
    return *this;
  }

  template <std::derived_from<val_t> derived_val_t>
  strong_ref& _move(strong_ref<derived_val_t>& ref) {
    release();
    _ptr   = static_cast<val_t*>(std::exchange(ref._ptr, nullptr));
    _block = std::exchange(ref._block, nullptr);
    return *this;
  }

  val_t*             _ptr   = nullptr;
  counted_ref_block* _block = nullptr;
};

} // namespace aether