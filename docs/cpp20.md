# C++20 and advanced C++ for data structures

[Repository home](../README.md) · [Project index](../projects/README.md) · [Example index](examples.md)

The C++17 core remains usable on its own. Modern extensions live under `include/cppds/cpp20/` in `namespace cppds::modern`. Include one header or `<cppds/cpp20/cpp20.hpp>`. They are deliberately absent from `<cppds/cppds.hpp>`.

## Build the modern track

```sh
python scripts/verify.py --cpp20
```

This checks both the C++17 baseline and C++20 additions. For CMake:

```sh
cmake -S . -B build/modern -DCPPDS_BUILD_CPP20=ON
cmake --build build/modern --config Debug --parallel
ctest --test-dir build/modern -C Debug --output-on-failure
```

Use `-G "MinGW Makefiles"` on a MinGW setup. With CMake before 3.20, run CTest from inside the build directory. The [setup guide](getting-started.md) explains compiler selection and multi-configuration builds.

Installed/subdirectory consumers opt in with:

```cmake
target_link_libraries(my_app PRIVATE cppds::cppds20)
```

The target propagates C++20 and system thread linkage. A direct GCC/Clang build uses `-std=c++20 -pthread -I include`; MSVC uses `/std:c++20 /EHsc /I include`. Use a compiler **and standard library** with the required features. The project does not silently disable a missing feature when C++20 is requested.

## Concepts: requirements at the interface

[StaticRingBuffer](../include/cppds/cpp20/static_ring_buffer.hpp) constrains capacity to be positive, values to be movable, and move construction to be nonthrowing. This expresses actual implementation needs at the template boundary. `StaticRingBuffer<int,0>` is rejected during compilation.

The range helpers constrain their input range and element construction. `smallest_k` also requires a sortable result iterator and comparator. A concept checks syntactic/type requirements; it cannot prove that a comparator obeys strict weak ordering or that a merge operation is associative.

Compare these requirements with the C++17 core's static assertions and documentation. Concepts improve diagnostics and overload selection; they do not eliminate the need for tests or semantic contracts.

## Ranges, views, projections, and spans

[Example 01](../examples/cpp20/01_ranges_span.cpp) filters in-stock products, transforms them into names, materializes the results, and sorts them. Views compose lazily; the backing product vector must remain alive while the view is used. A projection lets `ranges::sort` order records by `Product::stock` without writing another comparator. See the [ranges reference](https://en.cppreference.com/cpp/ranges).

`std::span<const T>` describes a borrowed contiguous range. It does not own memory or extend its lifetime. The `smallest_k` helper copies its span into a result vector before sorting, leaving the original input unchanged. In C++20, span indexing is not bounds checked. See [span's contract](https://en.cppreference.com/cpp/container/span).

`collect` is this repository's small C++20 materialization helper; `std::ranges::to` belongs to C++23. It forwards yielded values, so a transform producing `unique_ptr` values can transfer them into the result. An lvalue range of `unique_ptr` cannot be copied through this API.

## Compile-time storage and computation

[Example 02](../examples/cpp20/02_concepts_constexpr.cpp) tests FIFO behavior in a `static_assert`. The fixed ring owns an `array<optional<T>,N>` and allocates no backing storage. Its operations can execute during constant evaluation when the element type supports it, and the same implementation runs normally at runtime.

`constexpr` allows constant evaluation; `consteval` requires it at the call. The example uses a `consteval` capacity policy and `std::bit_ceil` to select a power of two for a bounded input. The ring itself does not require a power-of-two capacity and is tested with capacity seven.

A defaulted three-way comparison (`operator<=>`) on the example's `Version` record supplies lexicographic ordering and equality. This works well for simple value records; choose domain-specific ordering explicitly when member order is not the intended meaning.

## Coroutines and owned frames

[Example 03](../examples/cpp20/03_coroutine_traversal.cpp) implements lazy BFS using `Generator<size_t>`. Each iterator increment resumes the coroutine until its next `co_yield` or completion. A coroutine is not inherently a background thread or an asynchronous scheduler. See the [coroutine language reference](https://en.cppreference.com/cpp/language/coroutines).

The generator owns its coroutine frame through a handle. It starts suspended, destroys the frame on destruction/overwriting move assignment, and propagates coroutine exceptions from the resume operation. It is move-only and single-pass: calling `begin()` again observes the current position, and an exhausted generator does not restart.

The BFS function accepts its graph **by value**, moving a snapshot into the frame in the example. A borrowed `const Graph&` could dangle if traversal outlives the original graph. A yield reference is only valid until advancement or frame destruction; copy it if you need to retain it. Iterator copies share progress, so the range is an input range, not a forward range.

This teaching generator owns yielded values and is synchronous. It is not `std::generator` (C++23), does not support yielding references, nested delegation, asynchronous scheduling, or concurrent iteration. Destroying it early releases suspended local state and owned arguments.

## Concurrency with structured lifetime

The [task pipeline](../projects/task_pipeline/README.md) uses `jthread`, stop tokens, and a bounded `BlockingQueue`. The queue wraps the core circular queue with one mutex and separate readable/writable condition variables. Stop-aware waits use C++20's [`condition_variable_any::wait`](https://en.cppreference.com/cpp/thread/condition_variable_any/wait) overload.

`close` is a graceful completion signal: pending values remain available to readers. Cancellation is an early-exit request: a pop that observes cancellation returns no value even if one is queued. A stop request racing with an operation may arrive after its final cancellation check; it does not undo an already accepted push/pop. A false push consumes no queue slot, though its by-value argument may already have been moved from by the caller.

Size and closed status are synchronized snapshots, not reservations for a later operation. Use push/pop directly instead of check-then-act logic. The queue is neither lock-free nor guaranteed fair. Destruction requires all producers/consumers to have finished; the queue cannot join arbitrary external threads for you.

The pipeline's normal path closes and joins explicitly so all accepted jobs finish. `jthread`'s stop-on-destruction is useful for exceptional exit, but would be the wrong normal path if it cancelled workers before draining queued work.

## PMR and arena lifetime

[Example 04](../examples/cpp20/04_pmr_storage.cpp) uses a fixed backing byte array, a monotonic buffer resource, and PMR vector/string objects. **PMR is a C++17 feature**; this advanced example combines it with C++20 ranges sorting.

The resource is declared before its users and destroyed after them. Nested `pmr::string` values inherit the resource through allocator-aware construction. A null upstream resource causes allocation failure instead of silently falling back to the heap when the arena is exhausted. Monotonic deallocation does not reclaim individual allocations; resource release invalidates all storage obtained from it.

The example is an allocation-policy demonstration, not a claim that the entire executable performs no heap allocations. The core containers remain unchanged and are not made allocator-aware by this example.

## Extension API

| Header / API | Contract | Cost |
| --- | --- | --- |
| `static_ring_buffer.hpp`: `StaticRingBuffer<T,N>` | `size`, static `capacity`, `empty`, `full`, const `front`, `try_push`, `try_pop`; N > 0; full push returns false, empty pop returns nullopt, empty front throws | O(1) structural operations, O(N) inline storage |
| `range_algorithms.hpp`: `collect(range)` | Materialize an input range; elements must be constructible from its references; forwards temporary values | O(n) element constructions, O(n) output |
| `range_algorithms.hpp`: `smallest_k<T>(span,k,compare)` | Return up to k values sorted by comparator; copies input; zero/empty returns empty; default ascending order | O(n + n log(k+1)) time for clamped k, O(n) temporary storage |
| `generator.hpp`: `Generator<T>` | Default/move construction and move assignment; `begin`/sentinel `end`; single-pass const value references; coroutine exceptions propagate on resume | Frame storage + suspended algorithm state; each step costs the resumed work |
| `blocking_queue.hpp`: `BlockingQueue<T>(capacity)` | Positive capacity; nonthrowing move construction; `push(value,token={})`, `pop(token={})`, `close`, `closed`, `size`; no copy/move | O(1) queue work excluding scheduling/wait time; O(capacity) storage |

`StaticRingBuffer` has ordinary memberwise value semantics when the element type permits them. Moving it does not promise to empty the source; the source may contain moved-from values. `BlockingQueue` holds synchronization objects and disables copying/moving. Generator iterators observe the frame; destroying or replacing its owner invalidates them. Throwing stored destructors are unsupported.

`BlockingQueue::pop` uses nullopt for either observed cancellation or a closed-and-empty queue. This small API does not distinguish those causes. The producer input is passed by value, so moving an object into a failed push still transfers it into the call's parameter. The static ring has the same by-value push consideration.

## What is not included

C++20 modules and `std::format`, and C++23 facilities such as `std::expected`, `std::generator`, and `std::ranges::to`, are not prerequisites or claimed implementations here. The examples focus on features that illuminate container contracts and ownership. Future examples should declare their standard/library requirements explicitly and keep the baseline build working.

Try extending the generator with a lazy tree traversal, adding per-job error results to the pipeline, or comparing arena-backed temporary storage with normal allocation. Add lifetime and cancellation tests before increasing API scope.
