/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "logsys.h"
#include "int.h"

#include <chrono>
#include <filesystem>
#include <format>

namespace fs  = std::filesystem;
namespace chr = std::chrono;

namespace aeth {

void logsys::_init() {
  std::error_code ec;
  fs::path const  logdir = fs::weakly_canonical("logs", ec);
  if (ec)
    return;
  fs::create_directories(logdir, ec);
  if (ec)
    return;
  auto const        now   = chr::floor<chr::seconds>(chr::system_clock::now());
  std::string const pref  = std::format("{:%y.%m.%d-%H.%M.%S}", now);
  fs::path          logfp = logdir / std::format("{}.aeth.log", pref);
  /* handle naming collisions */
  for (u64 i = 1; fs::exists(logfp, ec); ++i) {
    if (ec)
      return;
    logfp = logdir / std::format("{}_{}.aeth.log", pref, i);
  }
  _file.open(logfp);
  _ok = _file.is_open();
}

void logsys::_shutdown() {
  if (!_ok)
    return;
  _file.close();
}

}