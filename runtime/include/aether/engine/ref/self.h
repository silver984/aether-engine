// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_ENGINE_REF_SELF_H__
#define __AETHER_ENGINE_REF_SELF_H__

#include <aether/engine/ref/weak.h>

namespace aether {

template <typename val_t>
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

  strong_ref<val_t> strong_self() const { return weak_.construct(); }
  weak_ref<val_t>   weak_self() const { return weak_; }

 private:
  void set_weak_self_ref(strong_ref<val_t> const& val) { weak_ = val; }

  weak_ref<val_t> mutable weak_;
};

} // namespace aether

#endif // __AETHER_ENGINE_REF_SELF_H__