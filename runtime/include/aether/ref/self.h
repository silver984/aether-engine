// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_REF_SELF_H_
#define AETHER_REF_SELF_H_

#include "weak.h"

namespace aether {

template <typename T>
class self_ref {
  template <typename>
  friend class strong_ref;

  template <typename>
  friend class weak_ref;

 public:
  using aether_self_ref = void;

  self_ref(self_ref const&) {}
  self_ref(self_ref&&) {}
  self_ref& operator=(self_ref const&) {}
  self_ref& operator=(self_ref&&) {}

 protected:
  self_ref()          = default;
  virtual ~self_ref() = default;

  [[nodiscard]] strong_ref<T> strong_self() const { return weak_.construct(); }
  [[nodiscard]] weak_ref<T>   weak_self() const { return weak_; }

 private:
  void init_self_ref(strong_ref<T> const& val) { weak_ = val; }

  weak_ref<T> mutable weak_;
};

} // namespace aether

#endif // AETHER_REF_SELF_H_