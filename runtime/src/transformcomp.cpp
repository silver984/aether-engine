/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "transformcomp.hpp"
#include "node.hpp"

#include <algorithm>
#include <numbers>

namespace aether {

void transformcomp::setpos(vec2f32 o) {
  setposx(o[0]);
  setposy(o[1]);
}

void transformcomp::setposx(float o) {
  if (_pos[0] == o)
    return;
  _pos[0] = o;
  _recursedirty();
}

void transformcomp::setposy(float o) {
  if (_pos[1] == o)
    return;
  _pos[1] = o;
  _recursedirty();
}

void transformcomp::setsize(vec2f32 o) {
  setsizex(o[0]);
  setsizey(o[1]);
}

void transformcomp::setsizex(float o) {
  if (_size[0] == o)
    return;
  _size[0] = o;
  _recursedirty();
}

void transformcomp::setsizey(float o) {
  if (_size[1] == o)
    return;
  _size[1] = o;
  _recursedirty();
}

void transformcomp::setanchor(vec2f32 o) {
  setanchorx(o[0]);
  setanchory(o[1]);
}

void transformcomp::setanchorx(float o) {
  o = std::clamp(o, 0.f, 1.f);
  if (_anchor[0] == o)
    return;
  _anchor[0] = o;
  _recursedirty();
}

void transformcomp::setanchory(float o) {
  o = std::clamp(o, 0.f, 1.f);
  if (_anchor[1] == o)
    return;
  _anchor[1] = o;
  _recursedirty();
}

void transformcomp::setshear(vec2f32 o) {
  setshearx(o[0]);
  setsheary(o[1]);
}

void transformcomp::setshearx(float o) {
  if (_shear[0] == o)
    return;
  _shear[0] = o;
  _recursedirty();
}

void transformcomp::setsheary(float o) {
  if (_shear[1] == o)
    return;
  _shear[1] = o;
  _recursedirty();
}

void transformcomp::setscale(vec2f32 o) {
  setscalex(o[0]);
  setscaley(o[1]);
}

void transformcomp::setscalex(float o) {
  o = std::max(0.f, o);
  if (_scale[0] == o)
    return;
  _scale[0] = o;
  _recursedirty();
}

void transformcomp::setscaley(float o) {
  o = std::max(0.f, o);
  if (_scale[1] == o)
    return;
  _scale[1] = o;
  _recursedirty();
}

void transformcomp::setrot(float o) {
  if (_rot == o)
    return;
  _rot = o;
  _recursedirty();
}

void transformcomp::setflip(vec2<bool> o) {
  setflipx(o[0]);
  setflipy(o[1]);
}

void transformcomp::setflipx(bool o) {
  if (_flip[0] == o)
    return;
  _flip[0] = o;
  _recursedirty();
}

void transformcomp::setflipy(bool o) {
  if (_flip[1] == o)
    return;
  _flip[1] = o;
  _recursedirty();
}

bool transformcomp::_init(void*) {
  if (!nodecomp::_init(nullptr))
    return false;
  _vc = this->owner()->addcomp<visibilitycomp>();
  return _vc != nullptr;
}

void transformcomp::_visit() {
  nodecomp::_visit();
  if (!_vc->val())
    return;
  if (_dirty) {
    _dirty = false;
    _updmat();
  }
}

void transformcomp::_on_owner_parented() {
  nodecomp::_on_owner_parented();
  _recursedirty();
}

void transformcomp::_updmat() {
  constexpr float d2r = std::numbers::pi_v<float> / 180.f;
  mat3 const      t   = mat3::translate(_pos);
  mat3 const      r   = mat3::rotrad(_rot * d2r);
  mat3 const      s   = mat3::scale(_scale * vec2f32(_flip[0] ? -1.f : 1.f, _flip[1] ? -1.f : 1.f));
  mat3 const      k   = mat3::skewrad(_shear * vec2f32(d2r));
  mat3 const      a   = mat3::translate(-_anchor * _size);
  _m                  = t * r * s * k * a;
  if (strongref<node> p = this->owner()->parent()) {
    if (strongref<transformcomp> tc = p->getcomp<transformcomp>())
      _m = tc->_m * _m;
  }
}

void transformcomp::_recursedirty() {
  if (_dirty)
    /* already dirty */
    return;
  _dirty = true;
  /* walk the tree */
  /* nodes that have a transform component will be marked dirty */
  for (strongref<node> const& o : this->owner()->children()) {
    if (strongref<transformcomp> t = o->getcomp<transformcomp>())
      t->_recursedirty();
  }
}

}