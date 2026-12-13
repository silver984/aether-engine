// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#include "weak.h"

namespace aether {

template <typename T>
class self_ref {
  template <typename>
  friend class strong_ref;

  template <typename>
  friend class weak_ref;

 public:
  using aether_self_ref_t = void;

  self_ref(self_ref const&) {}
  self_ref(self_ref&&) {}
  self_ref& operator=(self_ref const&) {}
  self_ref& operator=(self_ref&&) {}

 protected:
  self_ref()          = default;
  virtual ~self_ref() = default;

  strong_ref<T> _strong_self() const { return _weak.construct(); }
  weak_ref<T>   _weak_self() const { return _weak; }

 private:
  void _init_self_ref(strong_ref<T> const& val) { _weak = val; }

  weak_ref<T> mutable _weak;
};

} // namespace aether