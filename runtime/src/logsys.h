/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#pragma once

#include <fstream>

namespace aeth {

class logsys final {
 public:
  logsys() = default;

 private:
  void _init();
  void _shutdown();

  std::ofstream _file;

  bool _ok = false;

  friend class app;
};

}