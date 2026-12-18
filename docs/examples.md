# Runnable example index

[Build instructions](getting-started.md) · [Learning paths](learning-paths.md)

Every file has its own `main()`. Compile one file at a time with `-std=c++17 -I include`, or build all targets with CMake. The Python verification script compares each program's complete stdout with its committed expected-output fixture.

| Program / CMake target | Lesson | Expected output |
| --- | --- | --- |
| [01_std_sequences](../examples/01_std_sequences.cpp) | Array, vector, deque, list, forward_list | [Output](../tests/expected/01_std_sequences.txt) |
| [02_std_associative](../examples/02_std_associative.cpp) | Unique/repeated keys, ordered/unordered maps and sets | [Output](../tests/expected/02_std_associative.txt) |
| [03_std_adaptors_algorithms](../examples/03_std_adaptors_algorithms.cpp) | Stack, queue, heaps, sort/filter/transform/reduce | [Output](../tests/expected/03_std_adaptors_algorithms.txt) |
| [04_custom_linear](../examples/04_custom_linear.cpp) | Owning arrays/lists, stack/queue, bounded buffer | [Output](../tests/expected/04_custom_linear.txt) |
| [05_trees_and_heap](../examples/05_trees_and_heap.cpp) | Ordered keys, AVL balance, min/max heap | [Output](../tests/expected/05_trees_and_heap.txt) |
| [06_hashing_and_trie](../examples/06_hashing_and_trie.cpp) | Word frequency, exact versus prefix lookup | [Output](../tests/expected/06_hashing_and_trie.txt) |
| [07_graph_paths](../examples/07_graph_paths.cpp) | BFS, DFS, edge-count paths, weighted costs | [Output](../tests/expected/07_graph_paths.txt) |
| [08_range_queries](../examples/08_range_queries.cpp) | Dynamic sums, dynamic/static minima, ordered merges | [Output](../tests/expected/08_range_queries.txt) |
| [09_connectivity](../examples/09_connectivity.cpp) | Union-find and Kruskal's MST | [Output](../tests/expected/09_connectivity.txt) |
| [10_lru_cache](../examples/10_lru_cache.cpp) | Recency, eviction, updating an existing key | [Output](../tests/expected/10_lru_cache.txt) |
| [11_dependency_scheduler](../examples/11_dependency_scheduler.cpp) | Topological ordering and cycle detection | [Output](../tests/expected/11_dependency_scheduler.txt) |
| [12_custom_types](../examples/12_custom_types.cpp) | User-defined records, comparators, hashes | [Output](../tests/expected/12_custom_types.txt) |

## Optional C++20 examples

Build with `python scripts/verify.py --cpp20` or CMake's `CPPDS_BUILD_CPP20=ON`. These files need `-std=c++20`; the original twelve programs remain C++17.

| Program / CMake target | Lesson | Expected output |
| --- | --- | --- |
| [cpp20_01_ranges_span](../examples/cpp20/01_ranges_span.cpp) | Lazy views, constrained collection, spans, projections | [Output](../tests/expected/cpp20_01_ranges_span.txt) |
| [cpp20_02_concepts_constexpr](../examples/cpp20/02_concepts_constexpr.cpp) | Concepts, constexpr ring, consteval, bit utilities, spaceship comparison | [Output](../tests/expected/cpp20_02_concepts_constexpr.txt) |
| [cpp20_03_coroutine_traversal](../examples/cpp20/03_coroutine_traversal.cpp) | Owning generator and lazy graph traversal | [Output](../tests/expected/cpp20_03_coroutine_traversal.txt) |
| [cpp20_04_pmr_storage](../examples/cpp20/04_pmr_storage.cpp) | Arena allocation, nested allocator propagation, ranges sorting | [Output](../tests/expected/cpp20_04_pmr_storage.txt) |

The [sample project index](../projects/README.md) covers larger applications with their own command-line inputs. See [the advanced guide](cpp20.md) for version boundaries and lifetime rules.

## Suggested workflow

Read the source and predict the output before opening its fixture. Run it, change one input, and explain the difference. Do not update expected output just to silence a failing test: first check the intended behavior independently.

For example, in the graph program the fewest-edge route to vertex 4 has three edges, but the cheapest weighted route uses four edges and costs 7. Those results answer different questions.

The programs intentionally use fixed inputs and avoid unordered-container iteration in printed output. That keeps the examples reproducible across platforms without implying a stable hash-table traversal order.
