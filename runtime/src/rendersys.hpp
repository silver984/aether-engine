/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_RENDERER_HPP__
#define __AETHER_RENDERER_HPP__

#include "int.hpp"
#include "logsys.hpp"

#include <SDL3/SDL.h>

#include <glad/glad.h>

namespace aether {

class rendersys final {
 public:
  rendersys() = default;

 private:
  static void GLAPIENTRY _gllog(u32 src, u32 type, u32 id, u32 severity, int len, char const* msg, void const* data);

  void _init(logsys* logger, SDL_Window* window);
  void _shutdown();

  void _setdbg();
  void _begin();
  void _end(SDL_Window* window);

  logsys*       _logger = nullptr;
  SDL_GLContext _glctx  = nullptr;

  friend class app;
};

}

#endif