# Testing and performance experiments

[Verification script](../scripts/verify.py) · [Test source](../tests/test_main.cpp) · [CI configuration](../.github/workflows/ci.yml)

## Run the checks

```sh
python scripts/verify.py
python scripts/verify.py --compiler clang++
python scripts/verify.py --cpp20
```

The script compiles the baseline in C++17 mode with warnings treated as errors, runs library/project tests, compares example/project output, checks CLI success/error cases, independently compiles public and project headers, and checks local Markdown file links. With `--cpp20`, it also compiles the optional targets in C++20 mode with thread support. It supports GCC/Clang and honors `CXX` (a compiler path/name) and optional `CXXFLAGS`. It does not validate external URLs or Markdown anchor names.

Use CMake/CTest for MSVC or for normal build-system integration. CTest runs the test executable and example smoke tests. Exact-output checking and local-link checking are performed by the Python script, not by the CTest smoke tests.

## What is tested?

| Area | Evidence |
| --- | --- |
| Dynamic array | Random operations against vector, self-referencing append, deep copy/move, move-only values, injected copy failures and live-object accounting |
| Linked structures | Random operations against deque, reversal/erase/tail consistency, copy/move, long-chain iterative teardown |
| Stack/queue/ring | Removal order, empty errors, fixed-capacity wraparound, zero capacity |
| Heap | Random push/pop against a standard min-priority queue; bottom-up max-heap build |
| BST/AVL | Mixed operations against set, duplicate handling, successor transplant, all four rotation cases, cached heights and balance checks |
| Hash map | Collision-forcing hash, repeated growth, updates/erase/copy and missing keys |
| Trie | Empty strings, embedded null bytes, erase with surviving prefixes, random membership/prefix checks against a set |
| Range structures | Every subrange of small inputs, random point updates, invalid bounds, noncommutative string concatenation |
| Disjoint set | Union/find/component counts against an independent labeling model |
| Graph | Traversal, disconnected vertices, self-loops, directed cycles, negative weights, overflow, random Dijkstra comparisons against Floyd–Warshall |
| LRU | Eviction/update order, zero capacity, random operations against a deque model with forced hash collisions |
| Projects | Search intersections against token-set scans, weighted routes and reconstructed costs against Floyd–Warshall, sales corrections against vector scans, invalid input and numeric limits |
| C++20 | Compile-time constraints/ring operations, range materialization, move-only values, coroutine ownership/exception propagation, queue cancellation/closure, exactly-once delivery under multiple producers/consumers, ordered pipeline output |

Random generators use fixed seeds so failures are reproducible. Checks use a custom test helper rather than `assert`, so they remain active in release builds with `NDEBUG`. Millions of repeated comparisons are not millions of independent test scenarios; the group descriptions above explain what coverage actually means.

## Sanitizers and portability

With a suitable Linux GCC/Clang runtime:

```sh
python scripts/verify.py --compiler clang++ --sanitize --cpp20
```

AddressSanitizer can reveal invalid memory access; UndefinedBehaviorSanitizer can catch several forms of undefined behavior. They complement reference-model tests, which catch incorrect results. Sanitizers do not prove correctness or exhaust all inputs.

The CI workflow is configured for GCC and Clang on Linux, MSVC on Windows, and a Linux sanitizer job, including C++20 targets. A separate install/consumer step verifies both `cppds::cppds` and `cppds::cppds20` through `find_package`. Thread tests use latches, joining, and stop tokens instead of timing-sensitive sleeps. ASan/UBSan and functional concurrency tests do not replace ThreadSanitizer or prove absence of races. A workflow being present does not mean a remote CI run has already passed; consult GitHub Actions for actual run results after pushing.

## Benchmark methodology

[lookup.cpp](../benchmarks/lookup.cpp) compares membership queries in a linear vector scan, sorted-vector binary search, standard hash set, and the custom hash map. It generates identical data/queries outside timed regions, measures lookup only, checks hit counts, repeats runs, and reports median microseconds.

```sh
python scripts/verify.py --benchmark
```

Or use an optimized CMake build:

```sh
cmake -S . -B build/release -DCMAKE_BUILD_TYPE=Release -DCPPDS_BUILD_BENCHMARKS=ON
cmake --build build/release --config Release --parallel
```

Run `build/release/benchmark_lookup` on a single-configuration Unix build, or the corresponding `.exe`/configuration directory on Windows. The default workload is intentionally modest so the linear scan completes quickly.

Report compiler/version, optimization flags, CPU, workload size, hit ratio, and repeated-run variability with any measurements. This small experiment excludes construction and memory measurement and does not control CPU frequency or background processes. Fixed measurement order can influence cache state. Treat it as a learning tool, not a rigorous ranking or a claim that a custom structure outperforms standard containers.

## Remaining validation boundaries

Tests target a broad set of representative operations and edge cases. They do not exhaust all template instantiations, allocation failure sites, hardware architectures, floating-point behaviors, or concurrency scenarios. The library's documented supported-type requirements still apply. Extend tests alongside new APIs rather than inferring support from compilation alone.
