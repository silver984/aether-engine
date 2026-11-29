// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_UI_UI_H_
#define AETHER_UI_UI_H_

#include <aether/macros.h>
#include <aether/math/vec2.h>
#include <aether/ref.h>

#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aether::ui {

class AE_DLL element {
 public:
  virtual ~element()  = default;
  virtual void draw() = 0;
};

class AE_DLL text final : public element {
 public:
  explicit text(std::string_view value)
    : value_(value) {}
  void draw() override;

 private:
  std::string value_;
};

class AE_DLL separator final : public element {
 public:
  void draw() override;
};

class AE_DLL button final : public element {
 public:
  explicit button(std::string_view label)
    : label_(label) {}
  void draw() override;
  bool was_clicked() const { return was_clicked_; }

 private:
  std::string label_;
  bool        was_clicked_ = false;
};

class AE_DLL checkbox final : public element {
 public:
  explicit checkbox(std::string_view label, bool value = false)
    : label_(label)
    , value_(value) {}
  void draw() override;
  bool value() const { return value_; }
  void set_value(bool value) { value_ = value; }

 private:
  std::string label_;
  bool        value_;
};

class AE_DLL slider_float final : public element {
 public:
  slider_float(std::string_view label, float value, float minimum, float maximum);
  void  draw() override;
  float value() const { return value_; }
  void  set_value(float value);

 private:
  std::string label_;
  float       value_;
  float       minimum_;
  float       maximum_;
};

template <typename T, typename... Args>
strong_ref<T> create_element(Args&&... args) {
  T* ptr = mem::alloc<T>(std::forward<Args>(args)...);
  if (!ptr) {
    return nullptr;
  }

  strong_ref<T> out(ptr);
  if (!out) {
    mem::free(ptr);
  }
  return out;
}

class AE_DLL window final {
 public:
  explicit window(std::string_view title)
    : title_(title) {}

  static strong_ref<window> create(std::string_view title);

  void        set_size(vec2<float> size) { size_ = size; }
  vec2<float> size() const { return size_; }
  void        set_position(vec2<float> position) { position_ = position; }
  vec2<float> position() const { return position_; }
  void        set_visible(bool visible) { visible_ = visible; }
  bool        is_visible() const { return visible_; }

  strong_ref<text>         add_text(std::string_view value);
  void                     separator();
  strong_ref<button>       add_button(std::string_view label);
  strong_ref<checkbox>     add_checkbox(std::string_view label, bool value = false);
  strong_ref<slider_float> add_slider_float(std::string_view label, float value, float minimum,
                                            float maximum);
  void                     add_child(strong_ref<window> const& child);

 private:
  void draw();

  std::string                      title_;
  vec2<float>                      size_{400.0f, 300.0f};
  vec2<float>                      position_{};
  bool                             visible_ = true;
  std::vector<strong_ref<element>> elements_;
  std::vector<strong_ref<window>>  children_;

  friend class manager;
};

class AE_DLL manager final {
 public:
  void add_ui(strong_ref<window> const& value);
  void draw();

 private:
  std::vector<strong_ref<window>> windows_;
};

} // namespace aether::ui

#endif // AETHER_UI_UI_H_
