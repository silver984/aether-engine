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

file(GLOB AETHER_SOURCE CONFIGURE_DEPENDS src/*.cxx)
target_sources(ae_rt PRIVATE ${AETHER_SOURCE})

include(${CMAKE_SOURCE_DIR}/cmake/CPM.cmake)

CPMAddPackage(
  NAME              fmt
  GITHUB_REPOSITORY fmtlib/fmt
  GIT_TAG           12.1.0
  GIT_SHALLOW       TRUE
)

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

target_link_libraries(ae_rt PRIVATE fmt::fmt soloud)