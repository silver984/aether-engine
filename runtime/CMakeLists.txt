# Copyright (c) 2026 silver984 (https://github.com/silver984)
# SPDX-License-Identifier: GPL-3.0

add_library(aeth_runtime SHARED)
set_target_properties(aeth_runtime PROPERTIES OUTPUT_NAME "runtime")

include(GenerateExportHeader)

generate_export_header(
  aeth_runtime
  BASE_NAME        AETH
  EXPORT_FILE_NAME ${CMAKE_CURRENT_BINARY_DIR}/generated/aeth/export.h
)

target_include_directories(
  aeth_runtime PUBLIC
  include
  ${CMAKE_CURRENT_BINARY_DIR}/generated
)

file(GLOB AETHER_SOURCE CONFIGURE_DEPENDS src/*.cpp)
file(GLOB AETHER_GL_SOURCE CONFIGURE_DEPENDS src/gl/*.cpp)
file(GLOB AETHER_UTIL_SOURCE CONFIGURE_DEPENDS src/util/*.cpp)

target_sources(
  aeth_runtime PRIVATE
  ${AETHER_SOURCE}
  ${AETHER_GL_SOURCE}
  ${AETHER_UTIL_SOURCE}
)

if(MSVC)
  target_compile_options(aeth_runtime PRIVATE /EHs-c-)
else()
  target_compile_options(aeth_runtime PRIVATE -fno-exceptions)
endif()

include(${CMAKE_SOURCE_DIR}/cmake/CPM.cmake)

set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)

CPMAddPackage(
  NAME              SDL3
  GITHUB_REPOSITORY libsdl-org/SDL
  GIT_TAG           release-3.4.20
  GIT_SHALLOW       TRUE
)

add_library(glad STATIC)
set(GLAD_DIR ${CMAKE_SOURCE_DIR}/vendor/glad)
target_sources(glad PRIVATE ${GLAD_DIR}/src/glad.c)
target_include_directories(glad PUBLIC ${GLAD_DIR}/include)

target_link_libraries(
  aeth_runtime PUBLIC
  SDL3::SDL3
  glad
)

find_package(Python3 REQUIRED COMPONENTS Interpreter)

add_custom_command(
  TARGET aeth_runtime POST_BUILD
  COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/scripts/runtimepostbuild.py --source ${CMAKE_SOURCE_DIR} --output ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
  VERBATIM
)