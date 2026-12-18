# Design contracts and limitations

[API](api.md) · [Complexity](complexity.md) · [Testing](testing.md)

## Goals

The implementation favors inspectable algorithms, explicit ownership, checked teaching APIs, and reproducible examples. It does not aim for ABI compatibility with the standard library, allocator customization, full STL iterator conformance, or a uniform container interface where the underlying concepts differ.

This page describes the C++17 core. The optional [C++20 extensions](cpp20.md) have separate contracts, including a synchronized blocking queue. The [sample projects](../projects/README.md) demonstrate composition of these interfaces.

Core allocation/link/rotation/hash/range algorithms are implemented in this repository. Supporting standard containers are intentional:

| Implementation | Supporting facilities |
| --- | --- |
| Dynamic array | `std::allocator`, explicit construct/destroy |
| Linked list and trees | `unique_ptr` ownership; vectors for copied traversals |
| Stack / queue | The custom array / linked list |
| Circular queue | `vector<optional<T>>` for bounded slot storage |
| Heap | Vector storage; custom sift operations |
| Hash map | Vector of standard lists; custom hashing/rehashing logic |
| Trie | Vector of nodes, maps from byte to child index |
| Graph | Adjacency vectors and standard queue/priority queue for algorithms |
| Disjoint set / range structures | Vector storage; custom algorithms |
| LRU | Standard list + unordered map composition |

## Shared conventions

- Namespace: `cppds`. Minimum language standard: C++17.
- Indices are zero-based; range queries use `[begin,end)`.
- Duplicate tree keys/trie words are rejected; hash-map updates replace the value.
- Bounds-checked operations throw `out_of_range`; `DynamicArray::operator[]` is deliberately unchecked.
- No container is internally synchronized. Coordinate concurrent mutation externally.
- Destructors of stored objects must not throw. Ordering/equality/hash functions must remain consistent while their keys are stored.

## Type requirements

`DynamicArray<T>` requires copy construction or nonthrowing move construction. Copying requires copy construction; a throwing move-only element is intentionally rejected. The array's `noexcept` assignment body swaps state, but constructing its by-value argument can still throw before entry.

Linked list operations that insert values require move construction; equality lookup/erase require equality; copying/traversal requires copying. The heap requires movable/swappable values and a comparator. For heap mutations, comparison and swaps/moves must not throw; a throw after a partial sift is not repaired.

BST/AVL require a stable strict weak ordering. Value construction can throw before an insertion commits. Traversal copies values. Comparator exceptions during search happen before link mutation. Tree deletion transplants nodes and avoids assigning keys.

HashMap requires copyable keys/values because rehash rebuilds entries. Assignment uses copy-and-swap and requires nonthrowing swaps of its hash/equality functors. Value replacement inherits the value's assignment behavior. LRU requires stable nonthrowing hash/equality during mutation and copyable keys for its index. Neither implementation supports key mutation through the API.

Fenwick arithmetic must not throw; segment updates require nonthrowing merge/value assignment to preserve aggregate consistency. Segment-tree merge must be associative with a two-sided identity. Sparse tables copy values and require a strict comparator. Numeric types must represent all intermediate results. No generic range structure detects arithmetic overflow.

## Value semantics

| Types | Copy | Move / source afterward |
| --- | --- | --- |
| Array, list, stack, queue | Deep copy where element type permits | Ownership transfer; source empty and reusable |
| Circular queue | Independent slots | Source becomes a valid zero-capacity queue |
| Disjoint set | Independent partition | Source becomes a valid empty partition |
| HashMap, Trie, SegmentTree | Supported | No move overload; rvalues use copy operations |
| BinaryHeap, Graph, FenwickTree, SparseTable | Standard member value semantics | For implicitly moved objects, only destruction or reassignment is promised by this library |
| BST, AVL, LRU | Explicitly deleted | Explicitly deleted |

For ordinary nonthrowing element/functor assignments, memberwise copying of range/heap/graph objects is supported. An exception from a user-defined member copy assignment can leave partially updated members; no blanket guarantee is made for arbitrary throwing types. Use construction of a new object when experimenting with such types.

Trees disable value transfer to keep this version focused on search/balance mechanics. LRU also contains cross-member iterators that cannot be copied naively. These are documented API limits, not accidental compiler errors.

## Reference and iterator invalidation

| Type | Contract |
| --- | --- |
| DynamicArray | Reserve/growth that reallocates invalidates all element addresses. Pop/clear destroys removed elements. Push without growth preserves existing references, but changes end. Empty begin/end may both be null; avoid null-pointer subtraction. |
| LinkedList / Queue | Insertion and reversal preserve references to existing elements. Erasing/popping invalidates references to removed nodes. |
| Stack | Same rules as the backing DynamicArray. |
| CircularQueue | A front reference survives unrelated insertion; pop destroys that slot's value. Assignment destroys/replaces slots. |
| BinaryHeap | Do not retain top references across mutation; storage may relocate and values may swap positions. |
| HashMap | Rehash copies entries into new nodes, invalidating all old value pointers. Erase invalidates its removed value. Insertion without rehash preserves other value addresses. |
| LRUCache | Recency changes preserve value addresses. Erase, eviction, clear, and destruction invalidate removed entries. |
| Graph | `neighbors` returns the vertex's adjacency-vector reference; growing that vector can invalidate edge iterators/references. Assignment/destruction invalidates the adjacency reference itself. |

Traversal vectors returned by trees/list and path vectors returned by graphs are independent values. Swapping or moving supported containers can change which object owns a still-live element; do not assume addresses continue to belong to the original object.

## Exception safety

Tests explicitly inject copy-construction failures into array reserve/copy and check that live-object counts return to the correct value. Reserve cleans up partially constructed new storage. Initializer-list and copy constructors build through a temporary so construction failures do not leak raw storage.

Array push constructs its argument before growth. A later element-construction failure does not increase size; a successful prior reserve may already have increased capacity. Existing values remain valid within the supported element requirements, but this is not a promise that every observable property remains unchanged.

List insertion constructs a complete node before attaching it. Deep copying builds a temporary chain. Trees compare before modifying links and perform their structural rotations using nonthrowing ownership transfers.

Hash rehash builds replacement buckets before committing. A subsequent insertion failure may leave a larger bucket count while preserving membership. Updating an existing value has the guarantee of its assignment operator. Trie insertion failure may leave allocated nonterminal prefix paths; live membership/counts remain unchanged. Erase is logically lazy and intentionally retains paths.

Undirected graph insertion rolls back its first adjacency entry if allocation of the reverse entry fails. Graph traversals do not mutate graph state. Dijkstra checks representability before addition and rejects unsupported negative weights.

LRU insertion constructs a provisional list node, attempts the index entry, then evicts. Failure to create the index entry removes the provisional node. This depends on nonthrowing hashing/equality for mutation. Existing value replacement depends on value assignment. Heap sifts and aggregate updates require nonthrowing user operations; they do not implement rollback.

These are specific contracts, not a universal exception-safety certification. Tests do not exhaust every allocator failure or every possible user-defined type.

## Deliberate omissions

No doubly linked custom list, B/B+ tree, red-black tree, skip list, deque implementation, persistent tree, suffix array, lazy range updates, lock-free queue, or concurrent hash map is claimed here. Standard counterparts and external libraries cover many production use cases. The [exercise guide](exercises.md) describes sensible extensions; the [ecosystem guide](ecosystem.md) identifies further reading.

The library does not implement full iterator APIs for every class, custom allocators, serialization, polymorphic memory resources, or Unicode-aware trie semantics. These are meaningful separate design tasks and should be added with explicit contracts and tests.
