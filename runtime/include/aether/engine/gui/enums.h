// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_ENGINE_GUI_ENUMS_H__
#define __AETHER_ENGINE_GUI_ENUMS_H__

#include <type_traits>

namespace aether {

enum class gui_window_flags : int {
  none = 0,

  always_auto_resize          = 1 << 6,
  always_vertical_scrollbar   = 1 << 14,
  always_horizontal_scrollbar = 1 << 15,

  menu_bar             = 1 << 10,
  horizontal_scrollbar = 1 << 11,
  unsaved_document     = 1 << 18,

  no_titlebar                = 1 << 0,
  no_resize                  = 1 << 1,
  no_move                    = 1 << 2,
  no_scrollbar               = 1 << 3,
  no_scroll_with_mouse       = 1 << 4,
  no_collapse                = 1 << 5,
  no_background              = 1 << 7,
  no_saved_settings          = 1 << 8,
  no_mouse_inputs            = 1 << 9,
  no_focus_on_appearing      = 1 << 12,
  no_bring_to_front_on_focus = 1 << 13,
  no_nav_inputs              = 1 << 16,
  no_nav_focus               = 1 << 17,

  no_nav        = no_nav_inputs | no_nav_focus,
  no_decoration = no_titlebar | no_resize | no_scrollbar | no_collapse,
  no_inputs     = no_mouse_inputs | no_nav_inputs | no_nav_focus
};

} // namespace aether

namespace aether::enum_class_operators {

template <typename val_t>
concept enum_c = std::is_enum_v<val_t>;

template <enum_c val_t>
constexpr val_t operator|(val_t lhs, val_t rhs) {
  using under_t = std::underlying_type_t<val_t>;
  return static_cast<val_t>(static_cast<under_t>(lhs) | static_cast<under_t>(rhs));
}

template <enum_c val_t>
constexpr val_t operator&(val_t lhs, val_t rhs) {
  using under_t = std::underlying_type_t<val_t>;
  return static_cast<val_t>(static_cast<under_t>(lhs) & static_cast<under_t>(rhs));
}

template <enum_c val_t>
constexpr val_t operator^(val_t lhs, val_t rhs) {
  using under_t = std::underlying_type_t<val_t>;
  return static_cast<val_t>(static_cast<under_t>(lhs) ^ static_cast<under_t>(rhs));
}

template <enum_c val_t>
constexpr val_t operator~(val_t value) {
  using under_t = std::underlying_type_t<val_t>;
  return static_cast<val_t>(~static_cast<under_t>(value));
}

template <enum_c val_t>
constexpr val_t& operator|=(val_t& lhs, val_t rhs) {
  return lhs = lhs | rhs;
}

template <enum_c val_t>
constexpr val_t& operator&=(val_t& lhs, val_t rhs) {
  return lhs = lhs & rhs;
}

template <enum_c val_t>
constexpr val_t& operator^=(val_t& lhs, val_t rhs) {
  return lhs = lhs ^ rhs;
}

} // namespace aether::enum_class_operators

#endif // __AETHER_ENGINE_GUI_ENUMS_H__