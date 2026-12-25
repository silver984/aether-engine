/*
** Copyright (c) 2026 silver984 (https://github.com/silver984)
** SPDX-License-Identifier: GPL-3.0
*/

#ifndef __AETHER_ASSERT_HPP__
#define __AETHER_ASSERT_HPP__

#include <source_location>

namespace aether {

void assertion(char const* expr, std::source_location loc = std::source_location::current());

}

#define AETHER_ASSERT(__EXPR__)    ((__EXPR__) ? ((void) 0) : aether::assertion(#__EXPR__))
#define AETHER_ASSERTNULL(__PTR__) AETHER_ASSERT((__PTR__) != nullptr)

#endif