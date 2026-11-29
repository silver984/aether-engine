// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_ENGINE_LOG_H_
#define AETHER_ENGINE_LOG_H_

#include <fstream>

namespace aether {

class log final {
 public:
  log() = delete;

 private:
  static std::ofstream logfile_;
};

} // namespace aether

#endif // AETHER_ENGINE_LOGGER_H_