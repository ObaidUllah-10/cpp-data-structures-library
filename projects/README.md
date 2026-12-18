# Sample projects

[Repository home](../README.md) · [C++20 guide](../docs/cpp20.md)

These applications show how several structures cooperate around a real task. Each directory separates reusable logic in a header from a command-line `main.cpp`, and provides a README explaining inputs, design, and extensions.

| Project | Level | Standard | CMake target |
| --- | --- | --- | --- |
| [Document search](document_search/README.md) | Intermediate | C++17 | `project_document_search` |
| [Route planner](route_planner/README.md) | Intermediate | C++17 | `project_route_planner` |
| [Sales analytics](sales_analytics/README.md) | Intermediate | C++17 | `project_sales_analytics` |
| [Parallel task pipeline](task_pipeline/README.md) | Advanced | C++20 | `project_task_pipeline` |

## Build and verify

From the repository root:

```sh
python scripts/verify.py --cpp20
```

This runs library and project tests, checks demonstration outputs and additional CLI inputs, and verifies headers/documentation links. Omit `--cpp20` to build only C++17 programs.

With CMake:

```sh
cmake -S . -B build/projects -DCPPDS_BUILD_CPP20=ON
cmake --build build/projects --config Debug --parallel
ctest --test-dir build/projects -C Debug --output-on-failure
```

MinGW users should add `-G "MinGW Makefiles"` during configuration. Executables live in the build directory for single-configuration generators, or a configuration subdirectory such as `Debug/` for Visual Studio. On Windows use `.exe` and PowerShell's `.\` prefix. See [platform setup](../docs/getting-started.md) for details and older CTest usage.

The first three project programs build by default. The pipeline additionally needs `CPPDS_BUILD_CPP20=ON`. Set `CPPDS_BUILD_PROJECTS=OFF` when embedding the library and you do not need sample application executables.

## Suggested progression

1. Run a project's default demo, then provide your own command-line input.
2. Read its header and identify the data structure behind each operation.
3. Inspect its tests in [test_projects.cpp](../tests/test_projects.cpp) or [test_cpp20.cpp](../tests/test_cpp20.cpp).
4. Implement one extension from its README and add a reference-model test before expanding the CLI.

These are local command-line learning projects. They do not provide a web service, persistence layer, user authentication, or production deployment configuration.
