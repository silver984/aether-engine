/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_RENDERERSYS_HPP__
#define __AETHER_RENDERERSYS_HPP__

#include "imgbatcher.hpp"
#include "logsys.hpp"
#include "primtypes.hpp"

#include <SDL3/SDL.h>

#include <glad/glad.h>

namespace aether {

class renderersys final {
 public:
  renderersys() {}

 private:
  static void GLAPIENTRY _glcb(u32 src, u32 type, u32 id, u32 sev, i32 len, char const* msg, void const* ud);

  void _init(logsys* log, SDL_Window* window);
  void _shutdown();

  void _enabledbg();
  void _begin();
  void _end(SDL_Window* window);

  logsys*       _log   = nullptr;
  SDL_GLContext _glctx = nullptr;

  imgbatcher _imgbatcher;

  friend class app;
};

}

#endif