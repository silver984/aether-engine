/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#include "imgbatcher.hpp"

#include <ranges>

namespace aether {

void imgbatcher::_init() {
  _ebo = elembuf::gen();
  constexpr u64 quadlim(8192);
  constexpr u64 maxebo(quadlim * 6);
  u32           idxs[maxebo]{};
  for (u64 i : std::views::iota(u64(), quadlim)) {
    u32 const vtx = (u32) (i * 4);
    u64 const idx = i * 6;
    idxs[idx]     = vtx;
    idxs[idx + 1] = vtx + 1;
    idxs[idx + 2] = vtx + 2;
    idxs[idx + 3] = vtx + 1;
    idxs[idx + 4] = vtx + 3;
    idxs[idx + 5] = vtx + 2;
  }
  _ebo.upload(idxs, elembufusg::staticdraw);
}

void imgbatcher::_shutdown() {
  _ebo.release();
}

}