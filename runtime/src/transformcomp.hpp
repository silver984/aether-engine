/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_TRANSFORMCOMP_HPP__
#define __AETHER_TRANSFORMCOMP_HPP__

#include "mat3.hpp"
#include "vectypes.hpp"
#include "visibilitycomp.hpp"

namespace aether {

/*
** automatically adds the visibility component
*/
class transformcomp : public nodecomp {
 public:
  using nodecomp::nodecomp;

  void setpos(vec2f32 o);
  void setposx(float o);
  void setposy(float o);

  void setsize(vec2f32 o);
  void setsizex(float o);
  void setsizey(float o);

  void setanchor(vec2f32 o);
  void setanchorx(float o);
  void setanchory(float o);

  void setshear(vec2f32 o);
  void setshearx(float o);
  void setsheary(float o);

  void setscale(vec2f32 o);
  void setscalex(float o);
  void setscaley(float o);

  void setrot(float o);

  void setflip(vec2<bool> o);
  void setflipx(bool o);
  void setflipy(bool o);

  vec2f32 pos() const {
    return _pos;
  }

  vec2f32 size() const {
    return _size;
  }

  vec2f32 anchor() const {
    return _anchor;
  }

  vec2f32 shear() const {
    return _shear;
  }

  vec2f32 scale() const {
    return _scale;
  }

  float rot() const {
    return _rot;
  }

  vec2<bool> flip() const {
    return _flip;
  }

 protected:
  bool _init(void*) override;
  void _visit() override;

  void _on_owner_parented() override;

 private:
  void _updmat();
  void _recursedirty();

  strongref<visibilitycomp> _vc;

  mat3 _m = mat3::iden();

  vec2f32 _pos;
  vec2f32 _size;
  /* normalized */
  vec2f32 _anchor{0.5f};
  vec2f32 _shear;
  vec2f32 _scale{1.f};

  /* degrees */
  float _rot = 0.f;

  vec2<bool> _flip{false};

  bool _dirty = false;
};

}

#endif