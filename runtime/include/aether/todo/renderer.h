#pragma once

#include <aether/math/mat3.h>
#include <aether/rect.h>
#include <aether/rgba.h>

namespace aether::_renderer_impl {

struct draw_guard_ final {
  draw_guard_();
  ~draw_guard_();
};

void setup_2d_();

} // namespace aether::_renderer_impl

struct Texture;

namespace aether::renderer {
void draw_texture(Texture const& texture, rect<float> src, mat3 const& transform, rgba color);
} // namespace aether::renderer