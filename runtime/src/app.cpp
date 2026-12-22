/**
 * @b app.cpp
 * @author silver984 (https://github.com/silver984)
 * @copyright Copyright (c) 2026 silver984. Licensed under the GPL-3.0 License.
 */

#include "app.h"
#include "dthelper.h"
#include "framepacer.h"
#include "gl/shader.h"
#include "math/vec.h"

#include <glad/glad.h>

namespace aeth {

app::app() {
  _init();
}

app::~app() {
  _shutdown();
}

void app::run() {
  framepacer fp(240);
  dthelper   dt;
  while (_isrunning) {
    dt.sample();
    _pollevents();
    if (_ismini) {
      fp.nap();
      continue;
    }
    _update(dt.get());
    _draw();
  }
}

// void app::_gldebug(u32 src, u32 type, u32 id, u32 severity, int len, char const* msg, void const*) {
//   std::println("gl debug error | src: {}, type: {}, id: {}, severity: {}, len: {}, msg: {}", src, type, id, severity, id, len, msg);
// }

void app::_init() {
  _logger._init();
  _initsdl();
  _createsdlwindow();
  _createsdlglctx();
  glViewport(0, 0, 1280, 720);
  glClearColor(0.f, 0.f, 0.f, 1.f);
  /* turn on vsync */
  SDL_GL_SetSwapInterval(1);
  /* todo: move all this stuff below somewhere else */
  glshader vtxshader  = glshader::create(GL_VERTEX_SHADER);
  glshader fragshader = glshader::create(GL_FRAGMENT_SHADER);
  _prog               = glprog::create();
  vtxshader.set(gl_vtxshader_src);
  fragshader.set(gl_fragshader_src);
  vtxshader.compile();
  fragshader.compile();
  _prog.attach(vtxshader);
  _prog.attach(fragshader);
  _prog.link();
  _uproj             = gluni::from(_prog, "uproj");
  _usampler          = gluni::from(_prog, "usampler");
  glvtx const vtxs[] = {
    {.pos = vec2f(100.f, 0.f),   .texuv = vec2f(0.5f, 1.f), .color = vec4f(1.f, 0.f, 0.f, 1.f)},
    {.pos = vec2f(0.f,   200.f), .texuv = vec2f(0.f,  0.f), .color = vec4f(0.f, 1.f, 0.f, 1.f)},
    {.pos = vec2f(200.f, 200.f), .texuv = vec2f(1.f,  0.f), .color = vec4f(0.f, 0.f, 1.f, 1.f)}
  };
  vec4u8 const texcolor(255, 255, 255, 255);
  _vao         = glvtxarr::gen();
  glvtxbuf vbo = glvtxbuf::gen();
  _whitetex    = gltex::gen();
  _vao.bind();
  vbo.bind();
  vbo.upload(vtxs);
  _whitetex.bind(0);
  _whitetex.spec((u8*) &texcolor, vec2i(1, 1), GL_RGBA8, GL_RGBA);
  _whitetex.unbind();
  vbo.unbind();
  _vao.unbind();
  _isrunning = true;
  _ismini    = false;
}

void app::_shutdown() {
  _prog.release();
  SDL_GL_DestroyContext(_sdlglctx);
  SDL_DestroyWindow(_sdlwindow);
  SDL_Quit();
  _logger._shutdown();
}

void app::_initsdl() {
  SDL_Init(SDL_INIT_VIDEO);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);
}

void app::_createsdlwindow() {
  constexpr vec2i size(1280, 720);
  constexpr float sizequot = (float) size[0] / size[1];
  _sdlwindow               = SDL_CreateWindow("Aether Engine", size[0], size[1], SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
  SDL_SetWindowMinimumSize(_sdlwindow, size[0] / 2, size[1] / 2);
  SDL_SetWindowAspectRatio(_sdlwindow, sizequot, sizequot);
  _proj = mat3::orthoproj(size);
}

void app::_createsdlglctx() {
  _sdlglctx = SDL_GL_CreateContext(_sdlwindow);
  gladLoadGLLoader((GLADloadproc) SDL_GL_GetProcAddress);
  // glEnable(GL_DEBUG_OUTPUT);
  // glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
  // glDebugMessageCallback(_gldebug, nullptr);
  SDL_GL_MakeCurrent(_sdlwindow, _sdlglctx);
}

void app::_pollevents() {
  SDL_Event e;
  while (SDL_PollEvent(&e)) {
    switch (e.type) {
    case SDL_EVENT_QUIT:                      _isrunning = false; break;
    case SDL_EVENT_WINDOW_MINIMIZED:          _ismini = true; break;
    case SDL_EVENT_WINDOW_RESTORED:           _ismini = false; break;
    case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED: _onpixelsizechange(e); break;
    }
  }
}

void app::_update(float dt) {}

void app::_draw() {
  glClear(GL_COLOR_BUFFER_BIT);
  _prog.use();
  _uproj.mat3fv(_proj);
  _whitetex.bind(0);
  _usampler.uni1i(0);
  _vao.bind();
  /* todo: ebo */
  glDrawArrays(GL_TRIANGLES, 0, 3);
  _vao.unbind();
  _whitetex.unbind();
  _prog.unuse();
  SDL_GL_MakeCurrent(_sdlwindow, _sdlglctx);
  SDL_GL_SwapWindow(_sdlwindow);
}

void app::_onpixelsizechange(SDL_Event const& e) {
  vec2i const windowsize(e.window.data1, e.window.data2);
  vec2i       vpsize(windowsize);
  float const quot = (float) windowsize[0] / windowsize[1];
  vpsize[1]        = (int) (windowsize[0] / quot);
  if (vpsize[1] > windowsize[1]) {
    vpsize[0] = (int) (windowsize[1] / quot);
    vpsize[1] = windowsize[1];
  }
  glViewport((windowsize[0] - vpsize[0]) / 2, (windowsize[1] - vpsize[1]) / 2, vpsize[0], vpsize[1]);
}

} /* namespace aether */
