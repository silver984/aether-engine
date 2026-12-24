/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_EXP_HPP__
#define __AETHER_EXP_HPP__

#if defined(_WIN32) || defined(__CYGWIN__)
  #if defined(_MSC_VER)
    #define aether_exp __declspec(dllexport)
    #define aether_imp __declspec(dllimport)
  #elif defined(__GNUC__) || defined(__clang__)
    #define aether_exp __attribute__((dllexport))
    #define aether_imp __attribute__((dllimport))
  #else
    #define aether_exp
    #define aether_imp
  #endif
#else
  #if defined(__GNUC__) || defined(__clang__)
    #define aether_exp __attribute__((visibility("default")))
    #define aether_imp __attribute__((visibility("default")))
  #else
    #define aether_exp
    #define aether_imp
  #endif
#endif

#if defined(aether_buildlib)
  #define aether_lib aether_exp
#else
  #define aether_lib aether_imp
#endif

#endif