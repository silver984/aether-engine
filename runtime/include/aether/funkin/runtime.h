// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_FUNKIN_RUNTIME_H_
#define AETHER_FUNKIN_RUNTIME_H_

#include <aether/engine/core/basic_application.h>
#include <aether/engine/gui.h>
#include <aether/macros.h>

namespace aether {

class funkin_runtime final : public basic_application {
 public:
  AE_DLL static void launch();

 protected:
  void init() override;
  void update(float dt) override;
  void draw() override;

  constexpr std::string_view    window_title() const override { return "Aether Engine"; }
  constexpr vec2<std::uint32_t> window_size() const override {
    return vec2<std::uint32_t>(1280, 720);
  }
  constexpr vec2<std::uint32_t> minimum_window_size() const override {
    return vec2<std::uint32_t>(640, 480);
  }
  constexpr std::uint32_t window_fps() const override { return 240; }

 private:
  strong_ref<gui_window> debug_gui_;
  strong_ref<gui_text>   debug_gui_text_;

  std::uint32_t frames_since_second_ = 0;
  std::uint32_t running_fps_         = 0;

  float elapsed_since_second_ = 0.f;
};

} // namespace aether

#endif // AETHER_FUNKIN_RUNTIME_H_
