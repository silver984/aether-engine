# Copyright (c) 2026 silver984
# SPDX-License-Identifier: GPL-3.0

add_executable(launcher)
set_target_properties(launcher PROPERTIES OUTPUT_NAME "aether-launcher")

target_sources(launcher PRIVATE main.cxx)
target_link_libraries(launcher PRIVATE ae_rt)

set_target_properties(launcher PROPERTIES WIN32_EXECUTABLE TRUE)

if(MSVC)
  target_link_options(launcher PRIVATE /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  if(CMAKE_LINKER MATCHES "lld-link|link.exe")
    target_link_options(launcher PRIVATE -Wl,/subsystem:windows -Wl,/entry:mainCRTStartup)
  else()
    target_link_options(launcher PRIVATE -mwindows)
  endif()
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
  target_link_options(launcher PRIVATE -mwindows)
endif()

# todo: probably just put all of this functionality in a python script

# find_package(Python COMPONENTS Interpreter REQUIRED)
# add_custom_command(
#   TARGET launcher POST_BUILD
#   COMMAND ${Python_EXECUTABLE} scripts/resource_packer.py resources ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/aether
#   VERBATIM
# )

if(IS_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/licenses)
  add_custom_command(
    TARGET launcher POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E rm -rf ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/licenses
    VERBATIM
  )
endif()

add_custom_command(
  TARGET launcher POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/licenses ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/licenses
  VERBATIM
)

add_custom_command(
  TARGET launcher POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/LICENSE.md ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/LICENSE.md
  VERBATIM
)

add_custom_command(
  TARGET launcher POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/THIRD-PARTY-NOTICES.md ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/THIRD-PARTY-NOTICES.md
  VERBATIM
)