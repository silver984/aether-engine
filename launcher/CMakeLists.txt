# Copyright (c) 2026 silver984 (https://github.com/silver984)
# SPDX-License-Identifier: GPL-3.0

add_executable(aeth_launcher main.cpp)
set_target_properties(aeth_launcher PROPERTIES OUTPUT_NAME "AetherLauncher")
target_link_libraries(aeth_launcher PRIVATE aeth_runtime)
set_target_properties(aeth_launcher PROPERTIES WIN32_EXECUTABLE TRUE)

if(MSVC)
  target_link_options(aeth_launcher PRIVATE /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  if(CMAKE_LINKER MATCHES "lld-link|link.exe")
    target_link_options(aeth_launcher PRIVATE -Wl,/subsystem:windows -Wl,/entry:mainCRTStartup)
  else()
    target_link_options(aeth_launcher PRIVATE -mwindows)
  endif()
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
  target_link_options(aeth_launcher PRIVATE -mwindows)
endif()