/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_LOGSYS_HPP__
#define __AETHER_LOGSYS_HPP__

#include <condition_variable>
#include <deque>
#include <format>
#include <fstream>
#include <mutex>
#include <source_location>
#include <thread>
#include <type_traits>
#include <utility>

namespace aether {

template <typename... Args>
class logfmtstr final {
 public:
  template <typename Str>
  consteval logfmtstr(Str const& str, std::source_location loc = std::source_location::current())
    : _fmt(str)
    , _loc(loc) {}

  std::string strfrom(Args&&... args) const {
    return std::format(_fmt, std::forward<Args>(args)...);
  }

  std::source_location const& loc() const {
    return _loc;
  }

 private:
  std::format_string<Args...> _fmt;
  std::source_location        _loc;
};

template <typename... T>
using logfmtstr_identt = std::type_identity_t<logfmtstr<T...>>;

class logsys final {
 public:
  logsys() = default;

  template <typename... T>
  void trace(logfmtstr_identt<T...> fmt, T&&... args) {
    _rawlog("trace", fmt.strfrom(std::forward<T>(args)...), fmt.loc());
  }

  template <typename... T>
  void debug(logfmtstr_identt<T...> fmt, T&&... args) {
    _rawlog("debug", fmt.strfrom(std::forward<T>(args)...), fmt.loc());
  }

  template <typename... T>
  void info(logfmtstr_identt<T...> fmt, T&&... args) {
    _rawlog("info", fmt.strfrom(std::forward<T>(args)...), fmt.loc());
  }

  template <typename... T>
  void warn(logfmtstr_identt<T...> fmt, T&&... args) {
    _rawlog("warn", fmt.strfrom(std::forward<T>(args)...), fmt.loc());
  }

  template <typename... T>
  void error(logfmtstr_identt<T...> fmt, T&&... args) {
    _rawlog("error", fmt.strfrom(std::forward<T>(args)...), fmt.loc());
  }

 private:
  void _init();
  void _shutdown();

  void _thrloop();

  void _rawlog(std::string_view lvl, std::string str, std::source_location const& loc);

  std::ofstream           _file;
  std::thread             _thr;
  std::deque<std::string> _dq;
  std::mutex              _mtx;
  std::condition_variable _cv;

  bool _shuttingdown = false;
  bool _ok           = false;

  friend class app;
};

}

#endif