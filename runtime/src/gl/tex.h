/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "../int.h"
#include "../math/vec2.h"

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

  void spec(u8* data, vec2<size_t> bounds, u32 internalfmt, u32 fmt);
  void setfilter(u32 f);
  void release();

 private:
  gltex& _mov(gltex& o);
  bool   _iscurbound() const;

  u32 _id{};

  friend class gltex_bindgrd;
};

class gltex_bindgrd final {
 public:
  gltex_bindgrd(gltex const& o, u32 unit = 0);
  ~gltex_bindgrd();

 private:
  int _prev{};
};

} /* namespace aeth */