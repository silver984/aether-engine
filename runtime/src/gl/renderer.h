/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "../logsys.h"

namespace aeth {

class glrenderer final {
 public:
  glrenderer() = default;

 private:
  void _init();
  void _shutdown();

  logsys* _log = nullptr;

  friend class app;
};

} /* namespace aeth */