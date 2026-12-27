/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "vertexbuf.hpp"

namespace aether {

vertexbuf::vertexbuf(vertexbuf&& o) {
  _mov(o);
}

vertexbuf::~vertexbuf() {
  release();
}

vertexbuf& vertexbuf::operator=(vertexbuf&& o) {
  return _mov(o);
}

}