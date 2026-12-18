# Custom API reference

All types live in `namespace cppds`. Include the named header under `<cppds/...>` or use `<cppds/cppds.hpp>`. Methods listed with `size_t` indices use zero-based positions. Destructors release owned resources. This reference describes the implemented teaching interface, not an STL compatibility promise.

Optional C++20 types live in `cppds::modern` and use separate headers under `<cppds/cpp20/...>`. Their API contracts are in [the C++20 guide](cpp20.md#extension-api). The core umbrella remains C++17-only.

[Design contracts](design.md) · [Complexity](complexity.md) · [Examples](examples.md)

## Linear types

| Type / header | Operations | Results and errors |
| --- | --- | --- |
| `DynamicArray<T>` / `dynamic_array.hpp` | Default/initializer-list/copy/move construction; copy/move assignment; `swap`, `size`, `capacity`, `empty`, `reserve`, `clear`, `push_back`, `pop_back`, `back`, `at`, `operator[]`, `begin`, `end` | `at` checks indices; empty `back`/`pop_back` throw `out_of_range`; `[]` is unchecked; `reserve` changes capacity, not size |
| `LinkedList<T>` / `linked_list.hpp` | Default/copy/move construction; assignment; `swap`, `size`, `empty`, `front`, `back`, `push_front`, `push_back`, `pop_front`, `erase_first`, `contains`, `reverse`, `to_vector`, `clear` | Empty access/pop throws; erase returns whether the first equal value was removed; traversal returns a copy |
| `Stack<T>` / `stack.hpp` | `push`, `pop`, `top`, `size`, `empty` | LIFO; empty top/pop throws; pop returns void |
| `Queue<T>` / `queue.hpp` | `push`, `pop`, `front`, `back`, `size`, `empty` | FIFO; empty access/pop throws; pop returns void |
| `CircularQueue<T>` / `circular_queue.hpp` | Capacity constructor; copy/move/assignment; `swap`, `push`, `pop`, `front`, `size`, `capacity`, `empty`, `full` | Push returns false when full; no overwrite; empty front/pop throws; zero capacity is allowed |

Array/list/queue/ring mutable accessors have const overloads. Array/list/stack/queue copy operations require copyable values; ring copies additionally require the corresponding `optional<T>`/vector copy operations. Values with nonthrowing moves, including `unique_ptr`, work for the demonstrated owning linear containers when copy operations are not used.

## Ordered, priority, and lookup types

| Type / header | Operations | Results and errors |
| --- | --- | --- |
| `BinaryHeap<T,Compare=std::less<T>>` / `binary_heap.hpp` | Optional comparator constructor; vector + optional comparator constructor; `push`, `pop`, `top`, `size`, `empty` | Default is min-heap; top is const; empty top/pop throws |
| `BinarySearchTree<T,Compare=std::less<T>>` / `binary_search_tree.hpp` | Optional comparator constructor; `insert`, `erase`, `contains`, `inorder`, `size`, `empty`, `clear` | Unique keys; insert/erase return whether membership changed; traversal follows comparator order |
| `AVLTree<T,Compare=std::less<T>>` / `avl_tree.hpp` | Same key operations as BST, plus `height`, `is_balanced` | Empty height is 0; balance check is an O(n) diagnostic |
| `HashMap<K,V,Hash=std::hash<K>,Equal=std::equal_to<K>>` / `hash_map.hpp` | Constructor `(bucket_count=8,hash={},equal={})`; copy/assignment; `swap`, `insert_or_assign`, `find`, `at`, `contains`, `erase`, `clear`, `size`, `empty`, `bucket_count`, `load_factor` | New insert returns true, update false; find returns pointer/null; missing at throws; zero requested buckets becomes one |
| `Trie` / `trie.hpp` | Default/copy construction; assignment; `swap`, `insert`, `erase`, `contains`, `starts_with`, `clear`, `size`, `empty` | Text parameters are `string_view`; membership changes return bool; exact byte matching; empty string supported |

Heap/tree comparators require strict weak ordering. Trees do not expose mutable stored keys and disable copy/move. Hash-map keys and values must be copyable for growth; custom hash and equality must agree. `find` and `at` have const overloads. Trie `size()` counts unique live words, not nodes; `starts_with("")` is true exactly when at least one word is stored.

## Graph and connectivity

| Type / operation | Contract |
| --- | --- |
| `Graph(vertices,directed=false)` | Fixed vertices `[0,vertices)`; directed flag defaults to false |
| `add_edge(from,to,weight=1)` | Adds an edge (two adjacency entries for an undirected non-self edge); invalid endpoint throws |
| `size`, `directed`, `neighbors(vertex)` | Vertex count, direction flag, const adjacency-vector reference; invalid vertex throws |
| `bfs(start)`, `dfs(start)` | Return reachable visitation order as `vector<size_t>` |
| `shortest_path(start,target)` | `optional<vector<size_t>>`; fewest edges, weights ignored, nullopt if unreachable |
| `dijkstra(start)` | `vector<optional<long long>>`; nullopt for unreachable; negative edges throw `invalid_argument`; overflowing explored candidate throws `overflow_error` |
| `topological_sort()` | Optional ordering of all vertices; nullopt for a cycle; undirected input throws `invalid_argument` |
| `DisjointSet(count)` | Starts with `count` singleton components; copy/move/assignment supported |
| `find(i)`, `connected(a,b)`, `unite(a,b)` | Find representative, test membership, join groups; unite returns false when already joined; indices checked |
| `component_size(i)`, `components`, `size`, `swap` | Group size, current group count, original item count, state exchange |

Invalid graph vertices or disjoint-set indices throw `out_of_range`. Graph copies are independent; disjoint-set connectivity queries can compress paths. Graph weights can be negative for storage/BFS, but Dijkstra rejects them.

## Range queries and cache

| Type / header | Operations | Contract |
| --- | --- | --- |
| `FenwickTree<T=long long>` / `fenwick_tree.hpp` | Size constructor or vector constructor; `size`, `add(index,delta)`, `prefix_sum(end)`, `range_sum(begin,end)` | Increment updates; sums use half-open ranges; empty sum is `T{}` |
| `SegmentTree<T,Merge=std::plus<T>>` / `segment_tree.hpp` | Constructor `(vector,identity=T{},merge={})`; `size`, `set(index,value)`, `query(begin,end)` | Replacement updates; associative merge and two-sided identity required; empty query returns identity |
| `SparseTable<T,Compare=std::less<T>>` / `sparse_table.hpp` | Constructor `(vector,compare={})`; `size`, `query(begin,end)` | Static minimum in comparator order; `greater` gives maximum; empty queries throw |
| `LRUCache<K,V,Hash=std::hash<K>>` / `lru_cache.hpp` | Capacity constructor; `size`, `capacity`, `empty`, `get`, `peek`, `put`, `erase`, `clear` | Get refreshes recency, peek does not; lookup returns pointer/null; put may evict; zero capacity ignores puts; copy/move disabled |

All range bounds are checked; reversed ranges and endpoints beyond size throw `out_of_range`. Fenwick and segment aggregates require representable arithmetic. Sparse tables require copyable values. Range structures support value copying; see [design requirements](design.md) for exception boundaries.

## Error vocabulary

`std::out_of_range`: bad index/range, empty removal/access, or missing checked hash key. `std::invalid_argument`: unsuitable graph algorithm input. `std::overflow_error`: Dijkstra candidate distance overflow. `std::length_error`/`std::bad_alloc`: impossible capacity or allocation failure. Operations can also propagate exceptions from user-provided value operations, comparators, hashes, or merge functions within their documented requirements.
