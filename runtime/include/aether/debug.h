// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef __AETHER_DEBUG_H__
#define __AETHER_DEBUG_H__

#ifdef AETH_DBG

  #include <source_location>

namespace aether {

void assertion_failure(char const* expr, char const* msg = nullptr,
                       std::source_location loc = std::source_location::current());

}

#endif // AETH_DBG

#endif // __AETHER_DEBUG_H__