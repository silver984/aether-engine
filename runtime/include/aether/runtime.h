// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_RUNTIME_H_
#define AETHER_RUNTIME_H_

#include "engine/application.h"
#include "macros.h"

namespace aether {

class runtime final : public application {
 protected:
  bool init() override;
  void update(float dt) override;
  void draw() override;

  constexpr std::string_view window_title() const override { return "Aether Engine"; }

  constexpr vec2<std::uint32_t> window_size() const override {
    return vec2<std::uint32_t>(1280, 720);
  }

  constexpr vec2<std::uint32_t> minimum_window_size() const override {
    return vec2<std::uint32_t>(640, 480);
  }
};

AE_DLL void runtime_launch();

} // namespace aether

#endif // AETHER_RUNTIME_H_