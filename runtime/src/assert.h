// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#pragma once

#ifdef AETH_DBG

  #include <source_location>

namespace aether {
void assertion_failure(char const* expr, char const* msg = nullptr, std::source_location loc = std::source_location::current());
}

  #define AETH_ASSERT_MSG(__EXPR__, __MSG__) ((__EXPR__) ? ((void) 0) : aether::assertion_failure(#__EXPR__, __MSG__))
  #define AETH_ASSERT(__EXPR__)              AETH_ASSERT_MSG(__EXPR__, nullptr)
  #define AETH_ASSERT_NULL(__PTR__)          AETH_ASSERT((__PTR__) != nullptr)

#else // AETH_DBG
  #define AETH_ASSERT_MSG(__EXPR__, ...) (__EXPR__)
  #define AETH_ASSERT(__EXPR__, ...)     (__EXPR__)
  #define AETH_ASSERT_NULL(...)          ((void) 0)
#endif // AETH_DBG