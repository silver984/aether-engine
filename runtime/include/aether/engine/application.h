// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_ENGINE_APPLICATION_H_
#define AETHER_ENGINE_APPLICATION_H_

#include "renderer.h"
#include "window.h"

namespace aether {

class application {
 public:
  virtual ~application();

  template <std::derived_from<application> T, typename... Args>
  static unique_ref<T> create(Args&&... args) {
    unique_ref<T> out(new T(std::forward<Args>(args)...));
    if (out && out->init_interface()) {
      return out;
    }
    return nullptr;
  }

  void run();

  window*   get_window() { return window_.get(); }
  renderer* get_renderer() { return renderer_.get(); }

 protected:
  virtual bool init();
  virtual void update() {}
  virtual void draw() {}

  virtual constexpr std::string_view    window_title() const        = 0;
  virtual constexpr vec2<std::uint32_t> window_size() const         = 0;
  virtual constexpr vec2<std::uint32_t> minimum_window_size() const = 0;

 private:
  bool init_interface() { return init(); }

  unique_ref<window>   window_;
  unique_ref<renderer> renderer_;
};

} // namespace aether

#endif // AETHER_ENGINE_APPLICATION_H_