// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_ENGINE_CORE_GL_MANAGER_H__
#define __AETHER_ENGINE_CORE_GL_MANAGER_H__

#include <SDL3/SDL.h>

namespace aether {

class gl_manager final {
  friend class basic_application;

 public:
  ~gl_manager();

 private:
  static void init();
  static void shutdown();

 public:
  static gl_manager* get();

  SDL_GLContext ctx() const { return ctx_; }

 private:
  void clear();
  void make_current_ctx();

  SDL_GLContext ctx_ = nullptr;
};

} // namespace aether

#endif // __AETHER_ENGINE_CORE_GL_MANAGER_H__