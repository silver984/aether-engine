# Copyright (c) 2026 silver984
# SPDX-License-Identifier: GPL-3.0

add_library(ae_rt SHARED)

include(GenerateExportHeader)

generate_export_header(
  ae_rt
  BASE_NAME        AETHER
  EXPORT_FILE_NAME ${CMAKE_CURRENT_BINARY_DIR}/generated/aether/export.h
)

target_include_directories(
  ae_rt PUBLIC
  include
  ${CMAKE_CURRENT_BINARY_DIR}/generated
)

file(GLOB AETHER_GENERAL_SOURCE CONFIGURE_DEPENDS src/*.cxx)

if(NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
  list(REMOVE_ITEM SOURCES src/debug.cxx)
endif()

file(GLOB AETHER_ENGINE_SOURCE CONFIGURE_DEPENDS src/engine/*.cxx)

target_sources(
  ae_rt PRIVATE
  ${AETHER_GENERAL_SOURCE}
  ${AETHER_ENGINE_SOURCE}
)

if(MSVC)
  target_compile_options(ae_rt PRIVATE /EHs-c-)
else()
  target_compile_options(ae_rt PRIVATE -fno-exceptions)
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

CPMAddPackage(
  NAME              imgui
  GITHUB_REPOSITORY ocornut/imgui
  GIT_TAG           v1.93.1-docking
  GIT_SHALLOW       TRUE
  DOWNLOAD_ONLY     TRUE
)

add_library(
  imgui STATIC
  ${imgui_SOURCE_DIR}/imgui.cpp
  ${imgui_SOURCE_DIR}/imgui_draw.cpp
  ${imgui_SOURCE_DIR}/imgui_tables.cpp
  ${imgui_SOURCE_DIR}/imgui_widgets.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(
  imgui PUBLIC
  ${imgui_SOURCE_DIR}
  ${imgui_SOURCE_DIR}/backends
)

target_link_libraries(imgui PUBLIC SDL3::SDL3)

add_library(soloud STATIC)

set(SOLOUD_DIR ${CMAKE_SOURCE_DIR}/vendor/soloud)

file(GLOB_RECURSE SOLOUD_AUDIO_SOURCE ${SOLOUD_DIR}/src/audiosource/*.c*)
file(GLOB_RECURSE SOLOUD_CORE_SOURCE ${SOLOUD_DIR}/src/core/*.c*)
file(GLOB_RECURSE SOLOUD_FILTER_SOURCE ${SOLOUD_DIR}/src/filter/*.c*)

target_compile_definitions(soloud PRIVATE WITH_MINIAUDIO)
target_include_directories(soloud PUBLIC ${SOLOUD_DIR}/include)

target_sources(
  soloud PRIVATE
  ${SOLOUD_DIR}/src/backend/miniaudio/soloud_miniaudio.cpp
  ${SOLOUD_DIR}/src/c_api/soloud_c.cpp
  ${SOLOUD_AUDIO_SOURCE}
  ${SOLOUD_CORE_SOURCE}
  ${SOLOUD_FILTER_SOURCE}
)

target_link_libraries(
  ae_rt PUBLIC
  SDL3::SDL3
  glad
  imgui
  soloud
)

if(BUILD_TESTING)
  add_executable(ae_rt_ui_tests tests/ui_tests.cxx)
  target_link_libraries(ae_rt_ui_tests PRIVATE ae_rt)
  add_test(NAME ae_rt_ui_tests COMMAND ae_rt_ui_tests)
endif()
