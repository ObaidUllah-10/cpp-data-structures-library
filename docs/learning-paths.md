# Choose a learning path

[Back to the repository](../README.md)

Read an explanation, predict an example's output, run it, then change one operation. This is more useful than copying an implementation without tracing its state.

## Beginner: use containers confidently

Prerequisites: variables, loops, functions, and basic classes.

1. Read [C++ foundations](cpp-foundations.md), especially values versus references and RAII.
2. Follow [getting started](getting-started.md) and compile one program.
3. Read [standard-library containers](standard-library.md). Run examples [01](../examples/01_std_sequences.cpp), [02](../examples/02_std_associative.cpp), and [03](../examples/03_std_adaptors_algorithms.cpp).
4. Explain why a stack removes the newest item while a queue removes the oldest.
5. Read [linear structures](linear-structures.md), then trace `push_back` through an array growth.
6. Complete exercises 1–4 in [the exercise guide](exercises.md).

Checkpoint: choose a container for a playlist, a word counter, and a print queue. Explain your choice in terms of operations, not familiarity.

## Intermediate: implement and verify

Prerequisites: templates, references, smart pointers, and Big-O notation.

1. Read `DynamicArray` and `LinkedList` alongside their guides. Identify each owning pointer.
2. Read [trees and hashing](trees-and-hashing.md). Draw all four AVL rotation cases on paper.
3. Run [trees and heap](../examples/05_trees_and_heap.cpp) and [hashing and trie](../examples/06_hashing_and_trie.cpp).
4. Read [graphs](graphs.md), then compare a BFS path with a Dijkstra cost on the same graph.
5. Study one randomized test in [test_main.cpp](../tests/test_main.cpp). Notice that its reference model uses a different implementation.
6. Complete exercises 5–9 and run `python scripts/verify.py` after each change.

Checkpoint: explain why a hash map's average O(1) lookup does not imply a worst-case O(1) guarantee, and why an unbalanced BST can become a linked list in shape.

## Advanced: reason about contracts and tradeoffs

Prerequisites: object lifetime, copy/move semantics, exception safety, and algorithm analysis.

1. Read [design contracts](design.md). Check which classes permit copying and which explicitly forbid it.
2. Study the allocator-based array. Trace what happens if the third copy during `reserve` throws.
3. Read [range queries](range-queries.md). Test string concatenation in the segment tree: order matters even though grouping does not.
4. Read [cache composition](cache.md). Explain why copying the list and map members independently would break their relationship.
5. Run the [benchmark](testing.md#benchmark-methodology) and change the hit ratio. Keep your conclusions limited to the measured workload.
6. Complete exercises 10–14, then explore the [external library catalog](ecosystem.md).
7. Follow [C++20 and advanced C++](cpp20.md), then study the [parallel pipeline](../projects/task_pipeline/README.md). Explain why close-and-drain differs from cancellation.

Checkpoint: describe a container's invariant, supported type requirements, iterator/reference invalidation, time complexity, and behavior on failure before optimizing it.

## Suggested mini-projects

Four complete starting points are now available in [projects/](../projects/README.md). Each separates application logic from its CLI and includes automated tests. The table below suggests further extensions.

| Project | Reuse | Extension to implement |
| --- | --- | --- |
| Word-frequency report | Hash map example | Normalize punctuation and sort the final report |
| Build task planner | Dependency scheduler | Map string task names to graph vertex IDs |
| Road-network explorer | Graph paths | Print reconstructed weighted paths, not just costs |
| Recent-document service | LRU cache | Track hit/miss counters outside the cache |
| Daily-sales dashboard | Fenwick tree | Convert user-facing inclusive dates into half-open indices |

No project requires implementing every structure first. Pick the operations you need, then choose the structure.
