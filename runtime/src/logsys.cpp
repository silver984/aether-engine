/* Copyright (c) 2026 silver984 (https://github.com/silver984) */
/* SPDX-License-Identifier: GPL-3.0 */

#include "logsys.h"
#include "int.h"

#include <chrono>
#include <filesystem>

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
  if (!_ok)
    return;
  _thr = std::thread(&logsys::_thrloop, this);
}

void logsys::_shutdown() {
  if (!_ok)
    return;
  _mtx.lock();
  _shuttingdown = true;
  _mtx.unlock();
  _cv.notify_one();
  _thr.join();
  _file.close();
}

void logsys::_thrloop() {
  while (true) {
    std::unique_lock<std::mutex> lock(_mtx);
    _cv.wait(lock, [this] -> bool {
      return _shuttingdown || !_dq.empty();
    });
    if (_shuttingdown && _dq.empty())
      return;
    std::string const msg = std::move(_dq.back());
    _dq.pop_back();
    lock.unlock();
    _file << msg;
    _file.flush();
  }
}

void logsys::_rawlog(std::string_view lvl, std::string str, std::source_location const& loc) {
  if (!_ok)
    return;
  auto const        now      = chr::floor<chr::seconds>(chr::system_clock::now());
  std::string const filename = fs::path(loc.file_name()).filename().string();
  std::string const msg      = std::format("{:%H:%M:%S} | {}:{} | {} | {}\n", now, filename, loc.line(), lvl, str);
  _mtx.lock();
  _dq.emplace_front(std::move(msg));
  _mtx.unlock();
  _cv.notify_one();
}

} /* namespace aeth */