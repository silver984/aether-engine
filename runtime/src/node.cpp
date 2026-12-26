/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "node.hpp"
#include "assert.hpp"
#include "scene.hpp"

#include <algorithm>

namespace aether {

strongref<node> node::create(context const* ctx) {
  AETHER_ASSERTNULL(ctx);
  node* p = mem::alloc<node>(ctx);
  if (!p)
    return nullptr;
  strongref<node> o(p);
  if (!o)
    mem::free(p);
  return o;
}

bool node::addchild(strongref<node> const& o) {
  strongref<node> s = this->_strongthis();
  if (!o || o == s || o->_isdescendentof(s) || containschild(o))
    return false;
  o->removefromparent();
  _children.push_back(o);
  o->_parent = this->_strongthis();
  o->_on_parented();
  return true;
}

bool node::removechild(strongref<node> const& o) {
  if (o == this->_strongthis())
    return false;
  /* internal equality check via == operator */
  bool v = std::erase(_children, o) != 0;
  if (v)
    o->_on_removed();
  return v;
}

bool node::removefromparent() {
  strongref<node> p = _parent.get();
  if (!p)
    return false;
  p->removechild(this->_strongthis());
  return true;
}

bool node::containschild(strongref<node> const& o) {
  if (!o)
    return false;
  /* internal equality check via == operator also */
  bool f = std::ranges::contains(_children, o);
  return f;
}

strongref<scene> node::getscene() const {
  /* walk up the tree */
  /* root node has the scene stored as weak reference */
  strongref<node> o = this->_strongthis();
  while (o) {
    if (strongref<scene> s = o->_scene.get())
      return s;
    o = o->_parent.get();
  }
  return nullptr;
}

void node::_update(float dt) {
  for (auto const& o : _comps)
    o->_update(dt);
}

void node::_draw() {
  for (auto const& o : _comps)
    o->_visit();
  for (auto const& o : _comps)
    o->_draw();
}

bool node::_isdescendentof(strongref<node> const& o) const {
  /* walk up the tree starting from the parent */
  strongref<node> p = o->_parent.get();
  while (p) {
    if (p == o)
      return true;
    p = p->_parent.get();
  }
  return false;
}

void node::_on_parented() const {
  for (auto const& o : _comps)
    o->_on_owner_parented();
}

void node::_on_removed() const {
  for (auto const& o : _comps)
    o->_on_owner_removed();
}

}