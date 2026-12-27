/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_NODE_HPP__
#define __AETHER_NODE_HPP__

#include "context.hpp"
#include "nodecomp.hpp"
#include "ref.hpp"

#include <span>
#include <vector>

namespace aether {

class node final : public thisref<node> {
 public:
  node(context const* ctx)
    : ctx(ctx) {}

  static strongref<node> create(context const* ctx);

  strongref<node> addchild(strongref<node> const& o);

  strongref<node> removechild(strongref<node> const& o);
  strongref<node> removefromparent();

  bool containschild(strongref<node> const& o);

  /*
  ** due to the headaches of ownership, dont allow arbitrary creation of node components via a simple static create function
  ** instead, let the owning node create it for you instead
  ** additionally, youre also not able to push your component into a node
  */
  template <isnodecomp T>
  strongref<T> addcomp(void* data = nullptr) {
    /* if component already found, return it */
    if (strongref<T> c = getcomp<T>())
      return c;
    T* p = mem::alloc<T>(ctx);
    if (!p)
      return nullptr;
    strongref<T> o(p);
    if (o) {
      o->_owner = this->_weakthis();
      if (o->_initnvi(data)) {
        _comps.push_back(o);
        return o;
      }
      return nullptr;
    }
    mem::free(p);
    return nullptr;
  }

  template <isnodecomp T>
  strongref<T> getcomp() const {
    /* im not sure how bad this is */
    /* but before nerding out about probable performance, actually provide benchmarks */
    /* eitherway, this function should never be called per frame */
    for (strongref<nodecomp> const& c : _comps) {
      if (strongref<T> o = dynamic_strong_cast<T>(c))
        return o;
    }
    return nullptr;
  }

  template <isnodecomp T>
  bool removecomp() {
    strongref<T> c = getcomp<T>();
    /* false if component is null (not found) or if its in use somewhere else (presumably another component) */
    /* components can use other components as dependencies */
    /* because of this, arbitrary removals are guarded */
    if (!c || c.strongcount() > 2)
      return false;
    strongref<nodecomp> o = static_strong_cast<nodecomp>(c);
    std::erase(_comps, o);
    o->_owner.detach();
    return true;
  }

  strongref<node> parent() const {
    return _parent.get();
  }

  strongref<class scene> getscene() const;

  std::span<strongref<node> const> children() const {
    return _children;
  }

  std::span<strongref<nodecomp> const> comps() const {
    return _comps;
  }

  u64 childcount() const {
    return _children.size();
  }

  u64 recursechildcount() const;

  context const* const ctx;

 private:
  void _update(float dt);
  void _draw();

  bool _isdescendentof(strongref<node> const& o) const;

  void _on_parented() const;
  void _on_removed() const;

  std::vector<strongref<node>>     _children;
  std::vector<strongref<nodecomp>> _comps;
  weakref<node>                    _parent;
  weakref<class scene>             _scene;

  friend class scene;
};

}

#endif