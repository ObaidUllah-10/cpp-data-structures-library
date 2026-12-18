# Beyond this repository: C++ container libraries

[Standard library first](standard-library.md) · [Selection guide](complexity.md)

The core library and all checked examples here need no external dependency. This catalog gives directions for further exploration; it does not bundle, install, or claim compatibility with third-party releases. Check the selected release's compiler requirements, license, and API before integrating it.

| Library / official reference | What to explore | A useful question |
| --- | --- | --- |
| [C++ standard containers](https://en.cppreference.com/cpp/container) | Portable sequence, ordered, and unordered containers; adaptors and views | Does an existing standard container already meet the contract? |
| [Boost.Container](https://www.boost.org/library/latest/container/) | Additional container forms and storage policies | Can a different storage policy reduce allocation overhead? |
| [Boost.MultiIndex](https://www.boost.org/library/latest/multi_index/) | Several ordered/hashed indices over one collection | Do I need to query the same records by multiple keys? |
| [Boost.Heap](https://www.boost.org/library/latest/heap/) | Heap variants and richer priority-queue interfaces | Does the application need handles or priority updates? |
| [Boost.Intrusive](https://www.boost.org/library/latest/intrusive/) | Containers whose linkage is embedded in stored objects | Can I explicitly control object lifetime and membership? |
| [Abseil containers](https://abseil.io/docs/cpp/guides/container) | Swiss-table hash containers and B-tree ordered containers | What locality, pointer-stability, and iteration tradeoffs fit my workload? |

These are different designs with different contracts, not automatically faster replacements. For example, choosing between flat and node-based storage changes which addresses remain stable under mutation. Read those guarantees before migrating code that saves pointers or iterators.

## How to evaluate a library

1. Describe required operations and reference/iterator lifetimes.
2. Check the public API, supported compiler/standard-library combinations, and license.
3. Build a tiny program using the exact pinned version you intend to adopt.
4. Compare results against a simple reference implementation.
5. Benchmark realistic key types, sizes, hit ratios, and mutation patterns.
6. Record the additional dependency/build/maintenance cost.

## Further data structures to study

After the implementations in this repository, useful topics include red-black trees, B/B+ trees, skip lists, Bloom filters, suffix arrays, persistent trees, and concurrent queues. Each solves a more specific problem. For example, a Bloom filter trades exact membership for compact probabilistic rejection; it is not a drop-in exact set.

For advanced C++ storage, study allocator-aware containers, `std::pmr`, and non-owning views. The [standard container reference](https://en.cppreference.com/cpp/container) also distinguishes later-standard additions from the C++17 baseline used here.
