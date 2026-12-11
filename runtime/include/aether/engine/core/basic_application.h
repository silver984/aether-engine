// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_ENGINE_CORE_BASIC_APPLICATION_H__
#define __AETHER_ENGINE_CORE_BASIC_APPLICATION_H__

#include <aether/engine/math/vec2.h>
#include <aether/engine/mem.h>

#include <cstdint>
#include <string_view>

namespace aether {

class basic_application {
 public:
  virtual ~basic_application();

  template <std::derived_from<basic_application> derived_app_t, typename... args_t>
  static derived_app_t create(args_t&&... args) {
    derived_app_t out(std::forward<args_t>(args)...);
    out.dispatch_init();
    return out;
  }

  void run();

 protected:
  virtual void init();
  virtual void update(float dt) = 0;
  virtual void draw()           = 0;

  virtual constexpr std::string_view    window_title() const        = 0;
  virtual constexpr vec2<std::uint32_t> window_size() const         = 0;
  virtual constexpr vec2<std::uint32_t> minimum_window_size() const = 0;
  virtual constexpr std::uint32_t       window_fps() const          = 0;

 private:
  void dispatch_init() { init(); }
};

} // namespace aether

#endif // __AETHER_ENGINE_CORE_BASIC_APPLICATION_H__
