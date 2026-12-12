# Copyright (c) 2026 silver984 (https://github.com/silver984)
# SPDX-License-Identifier: GPL-3.0

cmake_minimum_required(VERSION 3.31...4.4)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(aether VERSION 1.0 LANGUAGES C CXX)

set(AETHER_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/aether)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${AETHER_OUTPUT_DIRECTORY}/bin)

add_compile_definitions($<$<CONFIG:Debug>:AETH_DBG>)

add_subdirectory(runtime)
add_subdirectory(launcher)