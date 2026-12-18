# Getting started

[Back to the repository](../README.md)

## Prerequisites

You need a compiler with C++17 support and its standard library. GCC, Clang, and Microsoft Visual C++ are supported build targets. The library itself needs no package manager or external dependencies. CMake and Python are optional conveniences.

Check what is installed:

```sh
g++ --version
clang++ --version
cmake --version
python --version
```

Only the tools you choose need to be present. If a command is missing, install that tool using your operating system's package manager or official installer. Do not try to compile `.hpp` files as separate programs.

## Windows

With MinGW-w64 GCC in `PATH`, open PowerShell in the repository root:

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -I include examples/04_custom_linear.cpp -o demo.exe
.\demo.exe
python scripts/verify.py
```

With Visual Studio C++ Build Tools, open **Developer PowerShell for Visual Studio**:

```powershell
cl /std:c++17 /EHsc /W4 /I include examples/04_custom_linear.cpp /Fe:demo.exe
.\demo.exe
```

The Python verification script accepts GCC/Clang flags, so use CMake/CTest for MSVC.

For a MinGW CMake build, `mingw32-make` must also be in `PATH`:

```powershell
cmake -S . -B build/cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug
cmake --build build/cmake --parallel
ctest --test-dir build/cmake --output-on-failure
```

For Visual Studio, omit `-G "MinGW Makefiles"` and use `--config Debug` when building and `-C Debug` with CTest. A build directory belongs to one generator/compiler; use a new directory when switching.

## Linux and macOS

From a terminal in the repository root:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -I include examples/04_custom_linear.cpp -o demo
./demo
python3 scripts/verify.py
```

On macOS, `clang++` from the command-line developer tools is the usual compiler:

```sh
python3 scripts/verify.py --compiler clang++
```

## Build everything with CMake

```sh
cmake -S . -B build/cmake -DCMAKE_BUILD_TYPE=Debug
cmake --build build/cmake --config Debug --parallel
ctest --test-dir build/cmake -C Debug --output-on-failure
```

The `ctest --test-dir` option requires CMake 3.20+. With CMake 3.16–3.19, change into `build/cmake` and run `ctest -C Debug --output-on-failure` there.

| Option | Default | Effect |
| --- | --- | --- |
| `CPPDS_BUILD_TESTS` | `ON` | Build the test runner and register tests |
| `CPPDS_BUILD_EXAMPLES` | `ON` | Build all example programs |
| `CPPDS_BUILD_PROJECTS` | `ON` | Build the three C++17 sample projects |
| `CPPDS_BUILD_CPP20` | `OFF` | Enable C++20 tests, examples, and the pipeline project (subject to the other build switches) |
| `CPPDS_BUILD_BENCHMARKS` | `OFF` | Build the lookup experiment |
| `CPPDS_SANITIZE` | `OFF` | Add ASan/UBSan flags for GCC/Clang targets |

For example, on a GCC/Clang installation with sanitizer runtimes:

```sh
cmake -S . -B build/sanitize -DCMAKE_BUILD_TYPE=Debug -DCPPDS_SANITIZE=ON
cmake --build build/sanitize --parallel
ctest --test-dir build/sanitize --output-on-failure
```

Sanitizer support depends on the toolchain and operating system. The CI configuration runs these checks on Linux. `CPPDS_SANITIZE` does not add sanitizer flags to MSVC.

## Use from another project

Copy the `include/cppds` directory into an include location, or use the repository as a CMake subdirectory:

```cmake
set(CPPDS_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(CPPDS_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CPPDS_BUILD_PROJECTS OFF CACHE BOOL "" FORCE)
add_subdirectory(path/to/cpp-data-structures-library cppds-build)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE cppds::cppds)
```

Alternatively, install the headers and CMake package into a local prefix:

```sh
cmake --install build/cmake --prefix /absolute/path/to/cppds-install
```

On Windows, use a Windows absolute path. In a consumer project:

```cmake
find_package(cppds 1 CONFIG REQUIRED)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE cppds::cppds)
```

Configure the consumer with `-DCMAKE_PREFIX_PATH=/absolute/path/to/cppds-install`. The [consumer smoke test](../tests/consumer/CMakeLists.txt) demonstrates a complete minimal project.

For modern headers, link `cppds::cppds20` instead of `cppds::cppds`. It requests C++20 and the platform's thread library through CMake's `Threads::Threads`; no third-party thread package is needed. Both interface targets are installed even when building the optional C++20 demonstrations is disabled. The C++17 umbrella header does not include modern headers.

Run `python scripts/verify.py --cpp20` or configure with `-DCPPDS_BUILD_CPP20=ON` to check the modern programs. Direct GCC/Clang commands need `-std=c++20 -pthread -I include`. MSVC uses `/std:c++20 /EHsc /I include`. A compiler and standard library implementing concepts, ranges, coroutines, `jthread`, and stop-aware `condition_variable_any` waits are required; a language-mode flag alone is not sufficient. See [the advanced guide](cpp20.md).

## Common setup problems

| Symptom | Fix |
| --- | --- |
| `cppds/...hpp: No such file` | Run from the repository root and pass `-I include` |
| Errors mentioning `optional`, `string_view`, or structured bindings | Enable C++17 and use a sufficiently recent compiler |
| PowerShell does not find the executable | Use `.\demo.exe`, including the dot and slash |
| Many definitions of `main` | Compile one example at a time; each is a complete program |
| CMake selects the wrong compiler | Start a fresh build directory and specify `-DCMAKE_CXX_COMPILER=...` |
| Debug tests seem slow | Randomized tests perform many checks; use Release for timing experiments |

Continue with [the learning paths](learning-paths.md).
