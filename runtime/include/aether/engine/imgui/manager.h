// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_ENGINE_IMGUI_MANAGER_H__
#define __AETHER_ENGINE_IMGUI_MANAGER_H__

#include <SDL3/SDL.h>

namespace aether {

class imgui_manager final {
 public:
  imgui_manager() = delete;

  static void init();
  static void shutdown();

  static void update(float dt);
  static void draw();

  static void process_event(SDL_Event const& e);
};

} // namespace aether

#endif // __AETHER_ENGINE_IMGUI_MANAGER_H__