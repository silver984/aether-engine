# AGENTS Instructions

Please refer to the [README.md](README.md) for a small overview of what this project is. Additionally, ignore directories: [runtime/include/todo/](runtime/include/todo/), and [runtime/src/todo/](runtime/src/todo/) as they contain old source code that is bound to be reformatted and brought back later on.

## General

- You may move and reorganize source code, however it's mandatory to explicitly mention when you've done this.
- You may create Python scripts that may help with production.

## C++ Coding Standards

This project requires C++23. It _should_ support clang, MSVC, and GCC, however it's been tested the most on clang, specifically `clang-cl`.

### CMake

This project is tested the most on version 4.4, however the root [CMakeLists.txt](CMakeLists.txt) says that the minimum requirement is version 3.31. 

Configuration and building is pretty simple. Just the usual:
```shell
cmake -DCMAKE_C_COMPILER=<c-compiler> -DCMAKE_CXX_COMPILER=<cxx-compiler> -DCMAKE_BUILD_TYPE=<build-type> -S <proj-root> -B <proj-root>/build -G <generator>
cmake --build <proj-root>/build
```

In case the project doesn't already have a local `CMakeUserPresets.json`, you may create it and use it for convenience (it is already ignored by `git` too):
```shell
cmake --preset <config-preset-name>
cmake --build --preset <build-preset-name>
```

### Practices

- Try to avoid STL smart pointers and simply just use the already written code for ref types (`strong_ref`, `weak_ref`, `unique_ref`).
  > Keep in mind that these types are single threaded and light weight compared to standard smart pointers. Still, prefer to use these as they most likely give less overhead overall.
- When you want to allocate memory, use the wrapper class: `mem`, as it tracks own engine allocations.
  ```cxx
  // example
  char* ptr = mem::alloc<char>();
  mem::free(ptr);
  ```
- Try to use modern C++23 features.
- Try to avoid massive class hierarchies.
- Prefer not to settle for globals, go for explicit dependency injection instead.
- Prefer `std::string_view` over `std::string const&`.
- Don't use `#pragma once`, use header guards instead.
- When using compiler specific features, try to unify functionality to work with other compilers as well.
- Use and write cross platform code.
- Forward declare only to avoid circular header include.
- Separate header includes into blocks. Aether headers always go first, STL headers always go last.
- Don't throw exceptions. You can use modern STL types (ex: `std::expected` for detailed errors), or simply return booleans or status enums.
  > The runtime already disables exceptions.
- When using the STL's filesystem library, use non-throwing function overloads (ones that use `std::error_code`).
- Use assertions using the already made `AE_ASSERT` macro.
  > Remember to use assertions pragmatically.
- In any case you want to vendor or introduce third party libraries, update [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md) and include their licenses inside the [licenses/](licenses/) directory.
- You may use C-style cast between arithmetic types. Anything else, use explicit C++ casts.
- Arrange class fields from highest byte alignment to lowest (up to bottom).
  ```cxx
  // example
  double field_0_; // 8 bytes
  float field_1_;  // 4 bytes
  bool field_2_;   // 1 byte
  ```
- Always use `<>` instead of `"` for includes. Additionally, do not write relative file paths.
  ```cxx
  // example
  #include <aether/foo/bar.h> // yes
  #include "../bar.h"         // no
  ```

### Naming convention

When writing or naming source files, use `snake_case`. For folders, use `kebab-case`. However for CMake source files, simply just follow the common convention out there. C++ file extension should be `.cxx`, headers should be `.h`

For `private` or `protected` class fields, don't prefix with `m_` but instead suffix with `_` (ex: `my_class_field_`).

### Formatting

- Always format using the given Python script: [format.py](scripts/format.py) (check usage first). CMake source files however don't have a strict formatting style.
  > Make sure you have `clang-format` for the Python script to work.
- Comment only when context is not apparent from the code.
  > No need for a comment to have proper sentence capitalization and ending period.
- Always add this license header when creating new source files:
  ```txt
  Copyright (c) 2026 silver984 (https://github.com/silver984)
  SPDX-License-Identifier: GPL-3.0
  ```

## Making Changes

When making changes, make sure that it's focused on one feature/fix or refer to the prompt given to you. Make sure you are also writing these changes on a new branch from `develop` (name is up to you, there's no convention yet). Once you are done (this means you have formatted your code and have already tested that it builds), make a pull request. Make sure to include a short explanation/description (no need for such depth, I'll still assess the code anyway).