cmake_minimum_required(VERSION 3.31.6)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(aether VERSION 1.0 LANGUAGES C CXX)

add_executable(app)

set(AETHER_BINARY_DIR ${CMAKE_BINARY_DIR}/bin)

set_target_properties(
  app PROPERTIES
  OUTPUT_NAME              "AetherEngine"
  RUNTIME_OUTPUT_DIRECTORY ${AETHER_BINARY_DIR}
)

target_include_directories(app PRIVATE include)

file(GLOB_RECURSE AETHER_SOURCE CONFIGURE_DEPENDS src/*.c*)
target_sources(app PRIVATE ${AETHER_SOURCE})

add_subdirectory(vendor)

# todo: make functions so this file is cleaner and things are modular

include(cmake/CPM.cmake)

CPMAddPackage(
  NAME              fmt
  GITHUB_REPOSITORY fmtlib/fmt
  GIT_TAG           12.1.0
  GIT_SHALLOW       TRUE
)

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
  set_target_properties(app PROPERTIES WIN32_EXECUTABLE TRUE)
  if(MSVC)
    target_link_options(
      app PRIVATE
      /SUBSYSTEM:WINDOWS
      /ENTRY:mainCRTStartup
    )
  elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    if(CMAKE_LINKER MATCHES "lld-link|link.exe")
      target_link_options(
        app PRIVATE
        -Wl,/subsystem:windows
        -Wl,/entry:mainCRTStartup
      )
    else()
      target_link_options(app PRIVATE -mwindows)
    endif()
  elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
    target_link_options(app PRIVATE -mwindows)
  endif()
  target_compile_definitions(app PRIVATE _WINDOWS)
endif()

find_package(Python COMPONENTS Interpreter REQUIRED)

# add_custom_command(
#   TARGET app POST_BUILD
#   COMMAND ${Python_EXECUTABLE} scripts/resource_packer.py resources ${AETHER_BINARY_DIR}/aether
#   VERBATIM
# )

if(IS_DIRECTORY ${AETHER_BINARY_DIR}/licenses)
  add_custom_command(
    TARGET app POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E rm -rf ${AETHER_BINARY_DIR}/licenses
    VERBATIM
  )
endif()

add_custom_command(
  TARGET app POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory licenses ${AETHER_BINARY_DIR}/licenses
  VERBATIM
)

add_custom_command(
  TARGET app POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy LICENSE.md ${AETHER_BINARY_DIR}/LICENSE.md
  VERBATIM
)

add_custom_command(
  TARGET app POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy THIRD-PARTY-NOTICES.md ${AETHER_BINARY_DIR}/THIRD-PARTY-NOTICES.md
  VERBATIM
)

