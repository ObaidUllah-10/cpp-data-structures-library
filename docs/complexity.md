# Choosing a structure and understanding its cost

[Standard library](standard-library.md) · [API](api.md)

Choose based on the operations you perform frequently. Consider ordering, index access, key uniqueness, memory layout, reference stability, and expected input size before comparing complexity.

## A practical decision table

| Need | First candidate | Why / alternative |
| --- | --- | --- |
| A general-purpose growable sequence | `std::vector` | Contiguous storage, cheap indexing; reserve known capacity |
| Fixed count known at compile time | `std::array` | No growth allocation |
| Insert/remove at both ends | `std::deque` | Does not shift the whole sequence |
| A LIFO/FIFO interface | `std::stack` / `std::queue` | Encodes the access policy |
| Repeated minimum/maximum extraction | A binary heap / `std::priority_queue` | No need to keep every element fully sorted |
| Ordered unique keys or range scans | `std::set` / `std::map` | Ordered traversal and logarithmic lookup |
| Key lookup without ordering | `std::unordered_map` | Average constant-time lookup; review collision behavior |
| Word-prefix queries | Trie | Shares prefixes and follows character transitions |
| Incremental connectivity | Disjoint set | Efficient union/find; cannot directly delete an edge |
| Dynamic sums with point increments | Fenwick tree | Small and specialized |
| Dynamic associative range aggregation | Segment tree | Supports different merge operations |
| Static range minimum/maximum | Sparse table | O(1) queries after preprocessing |
| Fixed-budget recent results | LRU cache | Evicts the least recently used entry |

## Custom implementation complexity

`n` = live elements, `h` = tree height, `L` = text length in bytes, `V` = graph vertices, `E` = stored adjacency entries. Costs assume constant-time element operations, comparison, hashing, and arithmetic unless stated otherwise.

| Structure | Operation costs | Storage |
| --- | --- | --- |
| Dynamic array | Index O(1); append amortized O(1), growth O(n); pop O(1); copy O(n) | O(capacity) |
| Singly linked list | Front/back access and push O(1); pop front O(1); find/erase by value/reverse O(n) | O(n) nodes |
| Stack | Top/pop O(1); push amortized O(1) | O(capacity) |
| Linked queue | Front/back/push/pop O(1) | O(n) nodes |
| Circular queue | Front/push/pop O(1); construction O(capacity) | O(capacity) |
| Binary heap | Top O(1); push/pop O(log n); build from vector O(n) | O(n) |
| Unbalanced BST | Find/insert/erase O(h), worst O(n); inorder/clear O(n) | O(n), traversal stack O(h) |
| AVL tree | Find/insert/erase O(log n); inorder and balance diagnostic O(n) | O(n), recursion O(log n) |
| Hash map | Find/erase average O(1), worst O(n); insertion amortized average O(1), individual rehash O(n) | O(n + buckets) |
| Trie | Insert/find/erase/prefix O(L log A), `A <= 256` byte alphabet | O(total allocated prefix nodes) |
| Disjoint set | Union/find amortized O(alpha(n)); initialization O(n) | O(n) |
| Fenwick tree | Build O(n); point add/prefix/range sum O(log n) | O(n) |
| Segment tree | Build O(n); point set/range query O(log n) | O(n) |
| Sparse table | Build O(n log n); min/max query O(1) | O(n log n) |
| LRU cache | Get/peek/put/erase average O(1), worst O(n); initial bucket reservation O(capacity) | O(capacity) |

Trie node allocation is retained after erase until `clear`, so memory tracks historical prefixes as well as live words. Numeric complexity for string concatenation in a segment tree does not apply unchanged: the merge cost grows with string length. The table counts structural steps, not total byte copying.

## Graph algorithms

| Algorithm | Time | Extra working storage |
| --- | --- | --- |
| BFS / fewest-edge path | O(V + E) | O(V) |
| Iterative DFS | O(V + E) | O(V + E) worst case for pending duplicates |
| Dijkstra with lazy heap entries | O(V + E + E log(E+1)) | O(V + E) |
| Topological sort | O(V + E) | O(V) |

All traversals allocate state for every vertex even when only one component is reachable. Dijkstra first scans all edges to reject negative weights. The `log(E+1)` bound accounts for this graph's support for parallel edges and the absence of decrease-key handles; for ordinary simple graphs it is commonly expressed as O((V+E) log V).

## Worst-case, average, amortized

- **Worst-case:** upper bound for any valid input of a given size.
- **Average:** depends on an input/hash-distribution model. Adversarial collisions can defeat hash-table expectations.
- **Amortized:** a bound over a sequence of operations, without assuming random inputs. Doubling array capacity spreads occasional expensive growth across many appends.

When an array grows through capacities 1, 2, 4, 8, its relocation work forms a geometric sum. Across n appends the sum is O(n), despite an individual append sometimes costing O(n).

For practical measurement, see [benchmark methodology](testing.md#benchmark-methodology).
