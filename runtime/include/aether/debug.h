// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_DEBUG_H_
#define AETHER_DEBUG_H_

#include <source_location>

namespace aether {

void assertion_failure(char const*          expr,
                       std::source_location loc = std::source_location::current());

}

#endif // AETHER_DEBUG_H_