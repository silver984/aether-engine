// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_ENGINE_IMGUI_WINDOW_H__
#define __AETHER_ENGINE_IMGUI_WINDOW_H__

#include <aether/engine/imgui.h>
#include <aether/engine/math/vec2.h>

#include <string_view>

namespace aether::imgui_scoped {

class window final {
 public:
  explicit window(std::string_view title, bool* open_state = nullptr, ImGuiWindowFlags flags = 0);
  ~window();

  explicit operator bool() const { return ok_; }

 private:
  bool ok_ = false;
};

} // namespace aether::imgui_scoped

#endif // __AETHER_ENGINE_IMGUI_WINDOW_H__