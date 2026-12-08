// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/gl_manager.h>
#include <aether/engine/window_manager.h>
#include <aether/gui/gui.h>
#include <aether/macros.h>

#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_sdl3.h>

#include <algorithm>

namespace {

aether::gui_manager* gui_manager_instance = nullptr;

}

namespace aether {

/// @protected
void gui_text::update() {
  ImGui::TextUnformatted(str_.c_str(), str_.data() + str_.size());
}

/// @protected
void gui_separator::update() {
  ImGui::Separator();
}

/// @protected
void gui_button::update() {
  was_clicked_ = ImGui::Button(this->str_.c_str());
}

/// @protected
void gui_checkbox::update() {
  ImGui::Checkbox(this->str_.c_str(), &val_);
}

/// @public
gui_slider_float::gui_slider_float(std::string_view str, float val, float min, float max)
  : gui_text(str)
  , val_(std::clamp(val, min, max))
  , min_(min)
  , max_(max) {
}

/// @public
void gui_slider_float::set_value(float val) {
  val_ = std::clamp(val, min_, max_);
}

/// @protected
void gui_slider_float::update() {
  ImGui::SliderFloat(this->str_.c_str(), &val_, min_, max_);
}

/// @note static
/// @public
unique_ref<gui_window> gui_window::create(std::string_view title) {
  gui_window* ptr = mem::alloc<gui_window>(title);
  if (!ptr) {
    return nullptr;
  }
  unique_ref<gui_window> ref(ptr);
  if (!ref) {
    mem::free(ptr);
  }
  return ref;
}

void gui_window::set_size(vec2<> size) {
  if (size_ == size) {
    return;
  }
  size_       = size;
  size_dirty_ = true;
}

void gui_window::set_position(vec2<> pos) {
  if (pos_ == pos) {
    return;
  }
  pos_       = pos;
  pos_dirty_ = true;
}

/// @public
unique_ref<gui_element> gui_window::remove_element(gui_element* element) {
  AE_ASSERT_NULLPTR(element);
  auto it = std::ranges::find_if(elements_, [element](unique_ref<gui_element>& owned_element) {
    return owned_element.get() == element;
  });
  if (it == elements_.end()) {
    return nullptr;
  }
  unique_ref<gui_element> ref = std::move(*it);
  elements_.erase(it);
  return ref;
}

/// @public
gui_window* gui_window::push_child(unique_ref<gui_window> child) {
  AE_ASSERT_NULLPTR(child);
  AE_ASSERT(child.get() != this);
  AE_ASSERT(child->parent_ == nullptr);
  AE_ASSERT(!child->is_ancestor(this));

  if (std::ranges::contains(children_, child)) {
    return nullptr;
  }

  gui_window* ptr = child.get();
  children_.emplace_back(std::move(child));
  ptr->parent_ = this;

  return ptr;
}

/// @public
unique_ref<gui_window> gui_window::pop_child(gui_window* child) {
  AE_ASSERT_NULLPTR(child);
  auto it = std::ranges::find_if(children_, [child](unique_ref<gui_window>& owned_child) {
    return owned_child.get() == child;
  });
  if (it == children_.end()) {
    return nullptr;
  }
  unique_ref<gui_window> ref = std::move(*it);
  children_.erase(it);
  ref->parent_ = nullptr;
  return ref;
}

/// @private
void gui_window::update() {
  if (parent_) {
    ImVec2 const cursor_pos = ImGui::GetCursorPos();
    ImGui::SetCursorPos(ImVec2(cursor_pos.x + pos_.x, cursor_pos.y + pos_.y));

    if (ImGui::BeginChild(title_.c_str(), ImVec2(size_.x, size_.y), flags_as_child_)) {
      update_contents();
    }

    ImGui::EndChild();
    return;
  }

  if (!is_visible_) {
    return;
  }

  if (pos_dirty_) {
    ImVec2 const vp_pos = ImGui::GetMainViewport()->Pos;
    ImGui::SetNextWindowPos(ImVec2(vp_pos.x + pos_.x, vp_pos.y + pos_.y), ImGuiCond_Always);
    pos_dirty_ = false;
  }

  bool const is_auto_resize = flags_ & ImGuiWindowFlags_AlwaysAutoResize;

  if (!is_auto_resize) {
    if (size_dirty_) {
      ImGui::SetNextWindowSize(ImVec2(size_.x, size_.y), ImGuiCond_Always);
      size_dirty_ = false;
    }
  }

  if (ImGui::Begin(title_.c_str(), &is_visible_, flags_)) {
    update_contents();
  }

  ImGui::End();
}

/// @private
void gui_window::update_contents() {
  for (unique_ref<gui_element>& element : elements_) {
    element->call_update();
  }
  for (unique_ref<gui_window>& child : children_) {
    child->update();
  }
}

/// @private
bool gui_window::is_ancestor(gui_window* other) {
  AE_ASSERT_NULLPTR(other);
  gui_window* p = parent_;
  while (p) {
    if (p == other) {
      return true;
    }
    p = p->parent_;
  }
  return false;
}

/// @private
/// @note static
void gui_manager::init() {
  gui_manager_instance = mem::alloc<gui_manager>();
  AE_ASSERT_NULLPTR(gui_manager_instance);

  {
    ImGuiContext* res = ImGui::CreateContext();
    AE_ASSERT_NULLPTR(res);
  }

  {
    bool res = ImGui_ImplSDL3_InitForOpenGL(window_manager::get()->sdl_handle(),
                                            reinterpret_cast<void*>(gl_manager::get()->ctx())) &&
               ImGui_ImplOpenGL3_Init("#version 330 core");
    AE_ASSERT(res == true);
  }

  ImGuiIO& io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
  io.IniFilename = nullptr;
}

/// @private
/// @note static
void gui_manager::shutdown() {
  mem::free(gui_manager_instance);
  gui_manager_instance = nullptr;

  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplSDL3_Shutdown();

  ImGui::DestroyPlatformWindows();
  ImGui::DestroyContext();
}

/// @note static
gui_manager* gui_manager::get() {
  AE_ASSERT_NULLPTR(gui_manager_instance);
  return gui_manager_instance;
}

/// @public
gui_window* gui_manager::push_window(unique_ref<gui_window> window) {
  AE_ASSERT_NULLPTR(window);
  gui_window* ptr = window.get();
  windows_.emplace_back(std::move(window));
  return ptr;
}

/// @private
void gui_manager::update() {
  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplSDL3_NewFrame();

  ImGui::NewFrame();

  for (unique_ref<gui_window>& window : windows_) {
    window->update();
  }

  // ImGui::ShowDemoWindow();
}

/// @private
void gui_manager::draw() {
  ImGui::Render();

  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

  ImGui::UpdatePlatformWindows();
  ImGui::RenderPlatformWindowsDefault();
}

/// @private
void gui_manager::process_event(SDL_Event const& event) {
  ImGui_ImplSDL3_ProcessEvent(&event);
}

} // namespace aether
