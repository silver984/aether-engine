// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_ENGINE_GUI_WINDOW_H__
#define __AETHER_ENGINE_GUI_WINDOW_H__

#include <aether/engine/gui/enums.h>
#include <aether/engine/math/vec2.h>
#include <aether/engine/ref.h>

#include <string>
#include <string_view>

namespace aether {

class gui_window final {
 public:
  using body_fn_t = void (*)(gui_window*);

  gui_window(std::string_view title);

  static strong_ref<gui_window> create(std::string_view title);

  void set_body(body_fn_t fn) { body_fn_ = fn; }

  void set_title(std::string_view title) { title_ = std::string(title); }

  void set_position(vec2<> pos);
  void set_size(vec2<> size);

  void toggle_visibility(bool val) { is_visible_ = val; }
  void toggle_absolute_position(bool val) { is_pos_abs_ = val; }

 private:
  void invoke_body();

  body_fn_t body_fn_ = nullptr;

  std::string title_;

  vec2<> pos_;
  vec2<> size_;

  gui_window_flags flags_ = gui_window_flags::none;

  bool is_visible_ = true;
  bool is_pos_abs_ = false;

  bool pos_dirty_  = true;
  bool size_dirty_ = true;
};

} // namespace aether

#endif // __AETHER_ENGINE_GUI_WINDOW_H__