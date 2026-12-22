/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "../int.h"
#include "../math/vec.h"

#include <glad/glad.h>

namespace aeth {

class gltex final {
 public:
  gltex()             = default;
  gltex(gltex const&) = delete;
  gltex(gltex&& o);

  ~gltex();

  gltex& operator=(gltex const&) = delete;
  gltex& operator=(gltex&& o);

  static gltex gen();

  void spec(u8* data, vec2i bounds, u32 internalfmt, u32 fmt);

  void setfilter(u32 f);

  void bind(u32 unit);
  void unbind();

  void release();

 private:
  gltex& _mov(gltex& o);

  u32 _curbound() const;

  u32 _id{};
  u32 _prevbound{};
};

} /* namespace aeth */