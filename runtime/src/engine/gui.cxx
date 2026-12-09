// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/core/gl_manager.h>
#include <aether/engine/core/window_manager.h>
#include <aether/engine/gui.h>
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
strong_ref<gui_window> gui_window::create(std::string_view title) {
  gui_window* ptr = mem::alloc<gui_window>(title);
  if (!ptr) {
    return nullptr;
  }
  strong_ref<gui_window> ref(ptr);
  if (!ref) {
    mem::free(ptr);
  }
  return ref;
}

/// @public
void gui_window::set_size(vec2<> size) {
  if (size_ == size) {
    return;
  }
  size_       = size;
  size_dirty_ = true;
}

/// @public
void gui_window::set_position(vec2<> pos) {
  if (pos_ == pos) {
    return;
  }
  pos_       = pos;
  pos_dirty_ = true;
}

/// @public
strong_ref<gui_element> gui_window::add_element(strong_ref<gui_element> const& element) {
  AE_ASSERT_NULLPTR(element);
  elements_.push_back(element);
  return element;
}

/// @public
strong_ref<gui_element> gui_window::remove_element(strong_ref<gui_element> const& element) {
  AE_ASSERT_NULLPTR(element);

  auto const it =
    std::ranges::find_if(elements_, [&element](strong_ref<gui_element> const& owned_element) {
      return owned_element == element;
    });

  if (it == elements_.end()) {
    return nullptr;
  }

  elements_.erase(it);
  return element;
}

/// @public
strong_ref<gui_window> gui_window::push_child(strong_ref<gui_window> const& child) {
  AE_ASSERT_NULLPTR(child);
  AE_ASSERT(child != strong_self());
  AE_ASSERT(child->parent_.is_expired());
  AE_ASSERT(!child->is_ancestor(strong_self()));

  if (std::ranges::contains(children_, child)) {
    return nullptr;
  }

  children_.push_back(child);
  child->parent_ = strong_self();
  return child;
}

/// @public
strong_ref<gui_window> gui_window::pop_child(strong_ref<gui_window> const& child) {
  AE_ASSERT_NULLPTR(child);

  strong_ref<gui_window> const self = strong_self();

  auto const it =
    std::ranges::find_if(children_, [&self, &child](strong_ref<gui_window> const& owned_child) {
      return owned_child == self;
    });

  if (it == children_.end()) {
    return nullptr;
  }

  children_.erase(it);
  child->parent_.detach();
  return child;
}

/// @private
void gui_window::update() {
  if (!parent_.is_expired()) {
    ImVec2 const relative_pos = is_abs_pos_ ? ImVec2(0.f, 0.f) : ImGui::GetCursorPos();
    ImGui::SetCursorPos(ImVec2(relative_pos.x + pos_.x, relative_pos.y + pos_.y));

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
    ImVec2 const relative_pos = is_abs_pos_ ? ImVec2(0.f, 0.f) : ImGui::GetMainViewport()->Pos;
    ImGui::SetNextWindowPos(ImVec2(relative_pos.x + pos_.x, relative_pos.y + pos_.y),
                            ImGuiCond_Always);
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
  for (strong_ref<gui_element> const& element : elements_) {
    element->call_update();
  }
  for (strong_ref<gui_window> const& child : children_) {
    child->update();
  }
}

/// @private
bool gui_window::is_ancestor(strong_ref<gui_window> const& other) {
  AE_ASSERT_NULLPTR(other);
  strong_ref<gui_window> p = parent_.construct();
  while (p) {
    if (p == other) {
      return true;
    }
    p = p->parent_.construct();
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
strong_ref<gui_window> gui_manager::push_window(strong_ref<gui_window> const& window) {
  AE_ASSERT_NULLPTR(window);
  windows_.push_back(window);
  return window;
}

/// @public
int gui_manager::viewport_count() const {
  return ImGui::GetPlatformIO().Viewports.Size;
}

/// @private
void gui_manager::update(float dt) {
  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplSDL3_NewFrame();

  ImGui::GetIO().DeltaTime = dt;
  ImGui::NewFrame();

  for (strong_ref<gui_window> const& window : windows_) {
    window->update();
  }

  ImGui::ShowDemoWindow();
}

/// @private
void gui_manager::draw(bool is_main_viewport_minimized) {
  ImGui::Render();

  if (!is_main_viewport_minimized) {
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
  }

  ImGui::UpdatePlatformWindows();
  ImGui::RenderPlatformWindowsDefault();
}

/// @private
void gui_manager::process_event(SDL_Event const& event) {
  ImGui_ImplSDL3_ProcessEvent(&event);
}

} // namespace aether
