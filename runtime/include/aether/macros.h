// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_MACROS_H__
#define __AETHER_MACROS_H__

// IWYU pragma: begin_exports

#ifdef AETH_DBG
  #include <aether/debug.h>
#endif // AETH_DBG

#include <aether/export.h>

// IWYU pragma: end_exports

#include <cassert>

#ifdef AETH_DBG
  #define AETH_ASSERT_MSG(__EXPR__, __MSG__)                                                       \
    ((__EXPR__) ? (void) 0 : aether::assertion_failure(#__EXPR__, __MSG__))
  #define AETH_ASSERT(__EXPR__)     AETH_ASSERT_MSG(__EXPR__, nullptr)
  #define AETH_ASSERT_NULL(__PTR__) AETH_ASSERT((__PTR__) != nullptr)
#else
  #define AETH_ASSERT_MSG(__EXPR__, ...) (__EXPR__)
  #define AETH_ASSERT(__EXPR__, ...)     (__EXPR__)
  #define AETH_ASSERT_NULL(...)          ((void) 0)
#endif

#endif // __AETHER_MACROS_H__