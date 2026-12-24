# Copyright (c) 2026 silver984 (https://github.com/silver984)
# SPDX-License-Identifier: GPL-3.0

add_executable(aetherlauncher main.cpp)
set_target_properties(aetherlauncher PROPERTIES OUTPUT_NAME "AetherLauncher")
target_link_libraries(aetherlauncher PRIVATE aetherlib)
set_target_properties(aetherlauncher PROPERTIES WIN32_EXECUTABLE TRUE)

if(MSVC)
  target_link_options(aetherlauncher PRIVATE /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  if(CMAKE_LINKER MATCHES "lld-link|link.exe")
    target_link_options(aetherlauncher PRIVATE -Wl,/subsystem:windows -Wl,/entry:mainCRTStartup)
  else()
    target_link_options(aetherlauncher PRIVATE -mwindows)
  endif()
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
  target_link_options(aetherlauncher PRIVATE -mwindows)
endif()