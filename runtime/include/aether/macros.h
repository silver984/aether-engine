// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_MACROS_H_
#define AETHER_MACROS_H_

// IWYU pragma: begin_exports

#ifdef AE_DEBUG
  #include <aether/debug.h>
#endif // AE_DEBUG

#include <aether/export.h>

// IWYU pragma: end_exports

#include <cassert>

// shorter name
#define AE_DLL AETHER_EXPORT

#ifdef AE_DEBUG
  #define AE_ASSERT(__EXPR__)        ((__EXPR__) ? (void) 0 : aether::assertion_failure(#__EXPR__))
  #define AE_ASSERT_NULLPTR(__PTR__) AE_ASSERT((__PTR__) != nullptr)
#else
  #define AE_ASSERT(...)         ((void) 0)
  #define AE_ASSERT_NULLPTR(...) ((void) 0)
#endif

#endif // AETHER_MACROS_H_