// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_IMGUI_IMGUI_H_
#define AETHER_IMGUI_IMGUI_H_

#include <aether/engine/math/vec2.h>
#include <aether/engine/ref.h>

#include <SDL3/SDL.h>

#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aether {

class gui_element {
  friend class gui_window;

 public:
  virtual ~gui_element() = default;

  template <std::derived_from<gui_element> T, typename... Args>
  static unique_ref<T> create(Args&&... args) {
    T* ptr = mem::alloc<T>(std::forward<Args>(args)...);
    if (!ptr) {
      return nullptr;
    }
    unique_ref<T> out(ptr);
    if (!out) {
      mem::free(ptr);
    }
    return out;
  }

 protected:
  virtual void update() = 0;

 private:
  void call_update() { update(); }
};

class gui_text : public gui_element {
 public:
  gui_text() = default;
  gui_text(std::string_view str) { set(str); }

  void set(std::string_view str) { str_ = std::string(str); }

 protected:
  void update() override;

  std::string str_;
};

class gui_separator final : public gui_element {
 protected:
  void update() override;
};

class gui_button final : public gui_text {
 public:
  using gui_text::gui_text;

  bool was_clicked() const { return was_clicked_; }

 protected:
  void update() override;

 private:
  bool was_clicked_ = false;
};

class gui_checkbox final : public gui_text {
 public:
  gui_checkbox(std::string_view str, bool def_val = false)
    : gui_text(str)
    , val_(def_val) {}

  bool value() const { return val_; }
  void set_value(bool val) { val_ = val; }

 protected:
  void update() override;

 private:
  bool val_;
};

class gui_slider_float final : public gui_text {
 public:
  gui_slider_float(std::string_view str, float val, float min, float max);

  float value() const { return val_; }
  void  set_value(float val);

 protected:
  void update() override;

 private:
  float val_;
  float min_;
  float max_;
};

class gui_window final : public self_ref<gui_window> {
  friend class gui_manager;

 public:
  gui_window(std::string_view title)
    : title_(title) {}

  static strong_ref<gui_window> create(std::string_view title);

  void set_flags(int flags) { flags_ = flags; }
  void set_flags_as_child(int flags) { flags_as_child_ = flags; }

  vec2<> size() const { return size_; }
  void   set_size(vec2<> size);

  vec2<> position() const { return pos_; }
  void   set_position(vec2<> pos);

  bool is_visible() const { return is_visible_; }
  void toggle_visible(bool val) { is_visible_ = val; }

  bool is_absolute_position() const { return is_abs_pos_; }
  void toggle_absolute_position(bool val) { is_abs_pos_ = val; }

  template <std::derived_from<gui_element> T, typename... Args>
  strong_ref<T> add_element(Args&&... args) {
    T* ptr = mem::alloc<T>(std::forward<Args>(args)...);

    if (!ptr) {
      return nullptr;
    }

    strong_ref<T> ref(ptr);

    if (!ref) {
      mem::free(ptr);
      return nullptr;
    }

    elements_.push_back(ref);
    return ref;
  }

  strong_ref<gui_element> remove_element(strong_ref<gui_element> const& element);

  strong_ref<gui_window> push_child(strong_ref<gui_window> const& child);
  strong_ref<gui_window> pop_child(strong_ref<gui_window> const& child);

 private:
  void update();
  void update_contents();

  bool is_ancestor(strong_ref<gui_window> const& other);

  std::vector<strong_ref<gui_element>> elements_;
  std::vector<strong_ref<gui_window>>  children_;

  weak_ref<gui_window> parent_ = nullptr;

  std::string title_;

  vec2<> size_{400.f, 300.f};
  vec2<> pos_;

  int flags_          = 0;
  int flags_as_child_ = 0;

  bool is_visible_ = true;
  bool is_abs_pos_ = false;
  bool pos_dirty_  = true;
  bool size_dirty_ = true;
};

class gui_manager final {
  friend class basic_application;
  friend class window_manager;

 private:
  static void init();
  static void shutdown();

 public:
  static gui_manager* get();

  strong_ref<gui_window> push_window(strong_ref<gui_window> const& window);
  int                    viewport_count() const;

 private:
  void update(float dt);
  void draw(bool is_main_viewport_minimized);

  void process_event(SDL_Event const& event);

  std::vector<strong_ref<gui_window>> windows_;
};

} // namespace aether

#endif // AETHER_IMGUI_IMGUI_H_
