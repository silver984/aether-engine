// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_IMGUI_IMGUI_H_
#define AETHER_IMGUI_IMGUI_H_

#include <aether/math/vec2.h>
#include <aether/ref.h>

#include <SDL3/SDL.h>

#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aether {

class imgui_element {
  friend class imgui_window;

 public:
  virtual ~imgui_element() = default;

  template <std::derived_from<imgui_element> T, typename... Args>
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

class imgui_text : public imgui_element {
 public:
  imgui_text() = default;
  imgui_text(std::string_view str) { set(str); }

  void set(std::string_view str) { str_ = std::string(str); }

 protected:
  void update() override;

  std::string str_;
};

class imgui_separator final : public imgui_element {
 protected:
  void update() override;
};

class imgui_button final : public imgui_text {
 public:
  using imgui_text::imgui_text;

  bool was_clicked() const { return was_clicked_; }

 protected:
  void update() override;

 private:
  bool was_clicked_ = false;
};

class imgui_checkbox final : public imgui_text {
 public:
  imgui_checkbox(std::string_view str, bool def_val = false)
    : imgui_text(str)
    , val_(def_val) {}

  bool value() const { return val_; }
  void set_value(bool val) { val_ = val; }

 protected:
  void update() override;

 private:
  bool val_;
};

class imgui_slider_float final : public imgui_text {
 public:
  imgui_slider_float(std::string_view str, float val, float min, float max);

  float value() const { return val_; }
  void  set_value(float val);

 protected:
  void update() override;

 private:
  float val_;
  float min_;
  float max_;
};

class imgui_window final {
  friend class imgui_manager;

 public:
  imgui_window(std::string_view title)
    : title_(title) {}

  static unique_ref<imgui_window> create(std::string_view title);

  void set_flags(int flags) { flags_ = flags; }
  void set_flags_as_child(int flags) { flags_as_child_ = flags; }

  // vec2<> size() const { return size_; }
  void set_size(vec2<> size) { size_ = size; }

  // vec2<> position() const { return position_; }
  void set_position(vec2<> val) { pos_ = val; }

  bool is_visible() const { return is_visible_; }
  void set_visible(bool val) { is_visible_ = val; }

  template <std::derived_from<imgui_element> T, typename... Args>
  T* add_element(Args&&... args) {
    T* ptr = mem::alloc<T>(std::forward<Args>(args)...);

    if (!ptr) {
      return nullptr;
    }

    unique_ref<T> ref(ptr);

    if (!ref) {
      mem::free(ptr);
      return nullptr;
    }

    elements_.emplace_back(std::move(ref));
    return ptr;
  }

  unique_ref<imgui_element> remove_element(imgui_element* element);

  imgui_window*            push_child(unique_ref<imgui_window> child);
  unique_ref<imgui_window> pop_child(imgui_window* child);

 private:
  void update();
  void update_contents();

  bool is_ancestor(imgui_window* other);

  std::vector<unique_ref<imgui_element>> elements_;
  std::vector<unique_ref<imgui_window>>  children_;

  imgui_window* parent_ = nullptr;

  std::string title_;

  vec2<> size_{400.f, 300.f};
  vec2<> pos_;

  int flags_          = 0;
  int flags_as_child_ = 0;

  bool is_visible_ = true;
};

class imgui_manager final {
  friend class basic_application;
  friend class window_manager;

 private:
  static void init();
  static void shutdown();

 public:
  static imgui_manager* get();

  imgui_window* push_window(unique_ref<imgui_window> window);

 private:
  void update();
  void draw();

  void process_event(SDL_Event const& event);

  std::vector<unique_ref<imgui_window>> windows_;
};

} // namespace aether

#endif // AETHER_IMGUI_IMGUI_H_
