# Copyright (c) 2026 silver984 (https://github.com/silver984)
# SPDX-License-Identifier: GPL-3.0

add_library(aetherlib SHARED)
set_target_properties(aetherlib PROPERTIES OUTPUT_NAME "runtime")

target_include_directories(aetherlib PUBLIC include)

file(GLOB AETHER_SOURCE CONFIGURE_DEPENDS src/*.cpp)
target_sources(aetherlib PRIVATE ${AETHER_SOURCE})

if(MSVC)
  target_compile_options(aetherlib PRIVATE /EHs-c-)
else()
  target_compile_options(aetherlib PRIVATE -fno-exceptions)
endif()

target_compile_definitions(aetherlib PRIVATE AETHER_BUILDLIB)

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
  aetherlib PUBLIC
  SDL3::SDL3
  glad
)

find_package(Python3 REQUIRED COMPONENTS Interpreter)

add_custom_command(
  TARGET aetherlib POST_BUILD
  COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/scripts/postbuild.py --source ${CMAKE_SOURCE_DIR} --output ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
  VERBATIM
)