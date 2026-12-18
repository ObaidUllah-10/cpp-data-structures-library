# C++ Data Structures Library

**Learn the standard containers. Build the structures behind them. Understand the tradeoffs.**

A learning repository with **16 core data structures**, **16 runnable examples**, **4 sample projects**, guided explanations, and deterministic tests. Start with everyday standard-library containers, then read and experiment with the implementations in `include/cppds/`.

The core library is header-only C++17 with no third-party runtime dependencies. An optional C++20 section adds concepts, ranges, spans, constexpr storage, coroutines, and cancellable concurrency. It has its own headers and CMake target, so existing C++17 code stays compatible.

## Start here

| Your experience | Suggested starting point |
| --- | --- |
| New to C++ data structures | [Getting started](docs/getting-started.md), then [standard library guide](docs/standard-library.md) |
| Comfortable with C++ basics | [Learning paths](docs/learning-paths.md), then [linear structures](docs/linear-structures.md) |
| Ready for implementation details | [Trees and hashing](docs/trees-and-hashing.md), [range queries](docs/range-queries.md), [design contracts](docs/design.md) |
| Want to build something practical | [Sample projects](projects/README.md): search, routes, analytics, and a task pipeline |
| Want modern C++ techniques | [C++20 and advanced C++](docs/cpp20.md): working examples and explicit contracts |
| Choosing a container for a project | [Selection and complexity guide](docs/complexity.md) and [external libraries](docs/ecosystem.md) |

## Run your first example

From the repository root, with GCC or Clang installed:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -I include examples/04_custom_linear.cpp -o demo
```

Run `./demo` on Linux/macOS or `.\demo.exe` in Windows PowerShell. Replace `g++` with `clang++` if needed. For Visual C++, see the [platform setup guide](docs/getting-started.md).

To compile the C++17 tests, examples, and projects, check their output, and verify standalone headers and local documentation links:

```sh
python scripts/verify.py
```

Add `--cpp20` to also verify every C++20 example, extension, and the parallel pipeline.

Python 3.8+ is needed only for this convenience script, not for the C++ library. On systems where Python is called `python3`, use that command instead.

### CMake build

Requires CMake 3.16+ and a C++17 compiler:

```sh
cmake -S . -B build/cmake -DCMAKE_BUILD_TYPE=Debug
cmake --build build/cmake --config Debug --parallel
ctest --test-dir build/cmake -C Debug --output-on-failure
```

For CMake 3.16–3.19, run `ctest -C Debug --output-on-failure` from inside `build/cmake` instead. Windows MinGW users should add `-G "MinGW Makefiles"` to the first command. More options, sanitizers, and installation instructions are in [getting started](docs/getting-started.md).

## Use it in your own code

```cpp
#include <cppds/avl_tree.hpp>
#include <iostream>

int main() {
    cppds::AVLTree<int> scores;
    for (int score : {40, 10, 30, 20}) scores.insert(score);
    scores.erase(10);
    for (int score : scores.inorder()) std::cout << score << ' ';
    // 20 30 40
}
```

Include individual headers, or use `<cppds/cppds.hpp>` for the whole library. Add `include/` to your compiler's include path. CMake consumers can link `cppds::cppds`; see [integration](docs/getting-started.md#use-from-another-project).

## What is implemented?

| Family | Custom implementations | Learn / run |
| --- | --- | --- |
| Linear | `DynamicArray`, `LinkedList`, `Stack`, `Queue`, `CircularQueue` | [Explanation](docs/linear-structures.md) · [Example](examples/04_custom_linear.cpp) |
| Ordered and priority | `BinarySearchTree`, `AVLTree`, `BinaryHeap` | [Explanation](docs/trees-and-hashing.md) · [Example](examples/05_trees_and_heap.cpp) |
| Lookup and prefixes | `HashMap`, `Trie` | [Explanation](docs/trees-and-hashing.md) · [Example](examples/06_hashing_and_trie.cpp) |
| Graph and connectivity | `Graph`, `DisjointSet` | [Explanation](docs/graphs.md) · [Paths](examples/07_graph_paths.cpp) · [Kruskal](examples/09_connectivity.cpp) |
| Range queries | `FenwickTree`, `SegmentTree`, `SparseTable` | [Explanation](docs/range-queries.md) · [Example](examples/08_range_queries.cpp) |
| Composition | `LRUCache` | [Explanation](docs/cache.md) · [Example](examples/10_lru_cache.cpp) |

Graph algorithms include BFS, iterative DFS, fewest-edge paths, Dijkstra, and topological sorting. The standard-library examples cover all C++17 sequence/associative container families, adaptors, and common algorithms. The [example index](docs/examples.md) lists every program and its checked output.

## Build practical projects

Each project includes reusable logic, a command-line program, documentation, and tests.

| Project | Structures and features | Standard |
| --- | --- | --- |
| [Document search](projects/document_search/README.md) | Inverted index, custom hash map, trie, AND queries, prefix suggestions, file input | C++17 |
| [Route planner](projects/route_planner/README.md) | Named graph, custom min-heap, weighted route reconstruction | C++17 |
| [Sales analytics](projects/sales_analytics/README.md) | Fenwick totals, segment-tree peaks, corrections and overflow checks | C++17 |
| [Parallel task pipeline](projects/task_pipeline/README.md) | Bounded blocking queue, `jthread`, stop tokens, ordered results | C++20 |

## Explore C++20

```sh
python scripts/verify.py --cpp20
```

Or enable the optional CMake targets:

```sh
cmake -S . -B build/modern -DCPPDS_BUILD_CPP20=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build/modern --config Debug --parallel
ctest --test-dir build/modern -C Debug --output-on-failure
```

Use the platform-specific generator guidance above for MinGW. The [advanced guide](docs/cpp20.md) explains four examples and the reusable `cppds::modern` APIs: range helpers, `StaticRingBuffer`, `Generator`, and `BlockingQueue`. CMake consumers link `cppds::cppds20` to opt into C++20 and system thread support.

## Read, practice, contribute

- [Learning paths](docs/learning-paths.md): beginner, intermediate, advanced.
- [C++ foundations](docs/cpp-foundations.md): references, ownership, templates, comparators, and exceptions.
- [API reference](docs/api.md): operations, return values, and failure behavior.
- [Exercises with hints](docs/exercises.md): extend the code and test your understanding.
- [Testing and benchmark methodology](docs/testing.md): what is checked and what timings mean.
- [Design and limitations](docs/design.md): lifetime, copying, invalidation, and implementation scope.
- [Contributing](CONTRIBUTING.md): build requirements and review checklist.

## Repository layout

```text
include/cppds/     Reusable C++17 implementations
include/cppds/cpp20/  Optional C++20 extensions
examples/         Twelve C++17 programs and four examples in cpp20/
projects/         Four documented sample applications with reusable logic
docs/             Learning guides, API, exercises, and design notes
tests/            Differential tests, output fixtures, package consumer
benchmarks/       Reproducible lookup experiment
scripts/          Compiler-based verification without CMake
cmake/            Installed CMake package configuration
.github/workflows/  GCC, Clang, MSVC, and sanitizer CI configuration
```

## Scope

This is an educational library, with deliberate simplifications documented alongside the code. Core algorithms are implemented here; supporting storage uses standard containers where that keeps the lesson focused. The LRU cache is explicitly a composition of standard containers. These classes are not drop-in STL replacements, and the repository does not claim to implement every data structure or provide production hardening. Use established standard/third-party containers when their contracts fit your application.

See [contributing](CONTRIBUTING.md) for development guidelines and license status.
