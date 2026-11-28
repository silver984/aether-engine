# Copyright (c) 2026 silver984
# SPDX-License-Identifier: GPL-3.0

cmake_minimum_required(VERSION 3.31...4.4)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(aether VERSION 1.0 LANGUAGES C CXX)

if(NOT WIN32)
  message(FATAL_ERROR "aether is not built for the current platform")
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_compile_definitions($<$<CONFIG:Debug>:AE_DEBUG>)

add_subdirectory(runtime)
add_subdirectory(launcher)