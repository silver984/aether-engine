# Copyright (c) 2026 silver984 (https://github.com/silver984)
# SPDX-License-Identifier: GPL-3.0

add_library(aether_runtime SHARED)
set_target_properties(aether_runtime PROPERTIES OUTPUT_NAME "runtime")

include(GenerateExportHeader)

generate_export_header(
  aether_runtime
  BASE_NAME        AETH
  EXPORT_FILE_NAME ${CMAKE_CURRENT_BINARY_DIR}/generated/aether/export.h
)

target_include_directories(
  aether_runtime PUBLIC
  include
  ${CMAKE_CURRENT_BINARY_DIR}/generated
)

file(GLOB AETHER_SOURCE CONFIGURE_DEPENDS src/*.cxx)
file(GLOB AETHER_GL_SOURCE CONFIGURE_DEPENDS src/gfx/*.cxx)

target_sources(
  aether_runtime PRIVATE
  ${AETHER_SOURCE}
  ${AETHER_GL_SOURCE}
)

if(MSVC)
  target_compile_options(aether_runtime PRIVATE /EHs-c-)
else()
  target_compile_options(aether_runtime PRIVATE -fno-exceptions)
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
  aether_runtime PUBLIC
  SDL3::SDL3
  glad
)

find_package(Python3 REQUIRED COMPONENTS Interpreter)

add_custom_command(
  TARGET aether_runtime POST_BUILD
  COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/scripts/runtime_post_build.py --source ${CMAKE_SOURCE_DIR} --output ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
  VERBATIM
)