/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_EXP_HPP__
#define __AETHER_EXP_HPP__

#if defined(_WIN32) || defined(__CYGWIN__)
  #if defined(_MSC_VER)
    #define AETHER_EXP __declspec(dllexport)
    #define AETHER_IMP __declspec(dllimport)
  #elif defined(__GNUC__) || defined(__clang__)
    #define AETHER_EXP __attribute__((dllexport))
    #define AETHER_IMP __attribute__((dllimport))
  #else
    #define AETHER_EXP
    #define AETHER_IMP
  #endif
#else
  #if defined(__GNUC__) || defined(__clang__)
    #define AETHER_EXP __attribute__((visibility("default")))
    #define AETHER_IMP __attribute__((visibility("default")))
  #else
    #define AETHER_EXP
    #define AETHER_IMP
  #endif
#endif

#if defined(AETHER_BUILDLIB)
  #define AETHER_LIB AETHER_EXP
#else
  #define AETHER_LIB AETHER_IMP
#endif

#endif