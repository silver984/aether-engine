/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "node.hpp"

#include <algorithm>

namespace aether {

strongref<node> node::create(context const* ctx) {
  node* ptr = mem::alloc<node>(ctx);
  if (!ptr)
    return nullptr;
  strongref<node> o(ptr);
  if (!o)
    mem::free(ptr);
  return o;
}

void node::addchild(strongref<node> const& o) {
  strongref<node> s = _strongthis();
  if (!o || o == s || o->_isdescendentof(s))
    return;
  strongref<node> p = o->_parent.get();
  if (p)
    p->rmvchild(o);
  o->_parent = _strongthis();
  _children.push_back(o);
}

bool node::contains(strongref<node> const& o) {
  if (!o)
    return false;
  bool f = std::ranges::contains(_children, o);
  return f;
}

bool node::_isdescendentof(strongref<node> const& o) const {
  /* walk up the tree */
  strongref<node> p = o->_parent.get();
  while (p) {
    if (p == o)
      return true;
    p = p->_parent.get();
  }
  return false;
}

}