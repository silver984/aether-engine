// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#include <aether/engine/gl_manager.h>
#include <aether/engine/window_manager.h>
#include <aether/imgui/imgui.h>
#include <aether/macros.h>

#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_sdl3.h>

#include <algorithm>

namespace {

aether::imgui_manager* imgui_manager_instance = nullptr;

}

namespace aether {

/// @protected
void imgui_text::update() {
  ImGui::TextUnformatted(str_.c_str(), str_.data() + str_.size());
}

/// @protected
void imgui_separator::update() {
  ImGui::Separator();
}

/// @protected
void imgui_button::update() {
  was_clicked_ = ImGui::Button(this->str_.c_str());
}

/// @protected
void imgui_checkbox::update() {
  ImGui::Checkbox(this->str_.c_str(), &val_);
}

/// @public
imgui_slider_float::imgui_slider_float(std::string_view str, float val, float min, float max)
  : imgui_text(str)
  , val_(std::clamp(val, min, max))
  , min_(min)
  , max_(max) {
}

/// @public
void imgui_slider_float::set_value(float val) {
  val_ = std::clamp(val, min_, max_);
}

/// @protected
void imgui_slider_float::update() {
  ImGui::SliderFloat(this->str_.c_str(), &val_, min_, max_);
}

/// @note static
/// @public
unique_ref<imgui_window> imgui_window::create(std::string_view title) {
  imgui_window* ptr = mem::alloc<imgui_window>(title);
  if (!ptr) {
    return nullptr;
  }
  unique_ref<imgui_window> ref(ptr);
  if (!ref) {
    mem::free(ptr);
  }
  return ref;
}

/// @public
unique_ref<imgui_element> imgui_window::remove_element(imgui_element* element) {
  AE_ASSERT_NULLPTR(element);
  auto it = std::ranges::find_if(elements_, [element](unique_ref<imgui_element>& owned_element) {
    return owned_element.get() == element;
  });
  if (it == elements_.end()) {
    return nullptr;
  }
  unique_ref<imgui_element> ref = std::move(*it);
  elements_.erase(it);
  return ref;
}

/// @public
imgui_window* imgui_window::push_child(unique_ref<imgui_window> child) {
  AE_ASSERT_NULLPTR(child);
  AE_ASSERT(child.get() != this);
  AE_ASSERT(child->parent_ == nullptr);
  AE_ASSERT(!child->is_ancestor(this));

  if (std::ranges::contains(children_, child)) {
    return nullptr;
  }

  imgui_window* ptr = child.get();
  children_.emplace_back(std::move(child));
  ptr->parent_ = this;

  return ptr;
}

/// @public
unique_ref<imgui_window> imgui_window::pop_child(imgui_window* child) {
  AE_ASSERT_NULLPTR(child);
  auto it = std::ranges::find_if(children_, [child](unique_ref<imgui_window>& owned_child) {
    return owned_child.get() == child;
  });
  if (it == children_.end()) {
    return nullptr;
  }
  unique_ref<imgui_window> ref = std::move(*it);
  children_.erase(it);
  ref->parent_ = nullptr;
  return ref;
}

/// @private
void imgui_window::update() {
  constexpr vec2<> empty_vec2;

  if (parent_) {
    ImGui::SetCursorPos(ImVec2(pos_.x, pos_.y));
    if (ImGui::BeginChild(title_.c_str(), ImVec2(size_.x, size_.y), flags_as_child_)) {
      update_contents();
    }
    ImGui::EndChild();
    return;
  }

  if (!is_visible_) {
    return;
  }

  ImGui::SetNextWindowPos(ImVec2(pos_.x, pos_.y), ImGuiCond_Always);
  bool const is_auto_resize = flags_ & ImGuiWindowFlags_AlwaysAutoResize;
  if (!is_auto_resize) {
    ImGui::SetNextWindowSize(ImVec2(size_.x, size_.y), ImGuiCond_Always);
  }
  if (ImGui::Begin(title_.c_str(), &is_visible_, flags_)) {
    update_contents();
  }
  ImGui::End();
}

/// @private
void imgui_window::update_contents() {
  for (unique_ref<imgui_element>& element : elements_) {
    element->call_update();
  }
  for (unique_ref<imgui_window>& child : children_) {
    child->update();
  }
}

/// @private
bool imgui_window::is_ancestor(imgui_window* other) {
  AE_ASSERT_NULLPTR(other);
  imgui_window* p = parent_;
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
void imgui_manager::init() {
  imgui_manager_instance = mem::alloc<imgui_manager>();
  AE_ASSERT_NULLPTR(imgui_manager_instance);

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
void imgui_manager::shutdown() {
  mem::free(imgui_manager_instance);
  imgui_manager_instance = nullptr;

  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplSDL3_Shutdown();

  ImGui::DestroyPlatformWindows();
  ImGui::DestroyContext();
}

/// @note static
imgui_manager* imgui_manager::get() {
  AE_ASSERT_NULLPTR(imgui_manager_instance);
  return imgui_manager_instance;
}

/// @public
imgui_window* imgui_manager::push_window(unique_ref<imgui_window> window) {
  AE_ASSERT_NULLPTR(window);
  imgui_window* ptr = window.get();
  windows_.emplace_back(std::move(window));
  return ptr;
}

/// @private
void imgui_manager::update() {
  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplSDL3_NewFrame();

  ImGui::NewFrame();

  for (unique_ref<imgui_window>& window : windows_) {
    window->update();
  }

  // ImGui::ShowDemoWindow();
}

/// @private
void imgui_manager::draw() {
  ImGui::Render();

  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

  ImGui::UpdatePlatformWindows();
  ImGui::RenderPlatformWindowsDefault();
}

/// @private
void imgui_manager::process_event(SDL_Event const& event) {
  ImGui_ImplSDL3_ProcessEvent(&event);
}

} // namespace aether
