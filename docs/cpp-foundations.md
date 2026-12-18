# C++ foundations for data structures

[Learning paths](learning-paths.md) · [Design contracts](design.md)

## Values, references, and pointers

`T value` owns a value. `T&` refers to an existing value and cannot represent absence. `T*` may be null and is used by lookup APIs here to mean “found or missing.” A pointer returned by `HashMap::find` or `LRUCache::get` does not own the stored object: do not `delete` it.

```cpp
cppds::HashMap<std::string, int> counts;
counts.insert_or_assign("apple", 3);
if (int* value = counts.find("apple")) {
    ++*value; // Modify the stored value, without copying it.
}
```

The complete include-and-build pattern is in [example 06](../examples/06_hashing_and_trie.cpp). Check the pointer before dereferencing it. An `optional` expresses the same idea for a returned value, such as an unreachable graph distance.

## Ownership and RAII

Resource Acquisition Is Initialization means tying a resource to an object's lifetime. A `unique_ptr<Node>` destroys its node when its owning object goes away. A raw `Node*` can observe a node without owning it. In `LinkedList`, the head and each `next` own nodes; the tail only observes the last node.

The array is different: it allocates raw storage, constructs exactly `size()` live elements, and destroys those elements before releasing the allocation. `capacity()` is storage space; it is not the number of constructed objects. This allows values that have no default constructor.

## Templates and type requirements

`DynamicArray<int>` and `DynamicArray<std::string>` instantiate the same algorithm for different types. Template code is in headers because a compiler normally needs its definition at the point of instantiation.

Generic does not mean every type is supported. Sorting needs an ordering; hashing needs a hash and equality relation. Copying a container requires copyable elements. Check [the API reference](api.md) for the operations exposed by each class and [design notes](design.md) for requirements.

## Const correctness

A `const` container allows observation, not mutation. The list has both `T& front()` and `const T& front() const`. A tree returns a copied traversal and exposes no mutable key reference: changing a stored ordering key without reinserting it would invalidate the tree's ordering.

## Copy and move

A copy should produce independent contents. A move can transfer ownership. `std::move` itself is a cast that allows move operations; it does not move anything on its own.

The array and list implement deep copying and ownership transfer. Trees and the LRU cache explicitly disable both copy and move in this teaching API. `HashMap`, `Trie`, and `SegmentTree` are copy-only; passing one as an rvalue can still invoke its copy constructor. This is a deliberate scope choice, not a claim about what production containers should support.

## Comparators

A comparator must describe a strict weak ordering: an element does not precede itself, and ordering must be consistent. For integer ordering, `<` works and `<=` does not.

```cpp
cppds::BinaryHeap<int> smallest_first;
cppds::BinaryHeap<int, std::greater<int>> largest_first;
```

Our heap interprets `compare(a,b)` as “a has higher priority.” This convention differs from `std::priority_queue`, whose default `std::less` gives a max-heap. [Example 12](../examples/12_custom_types.cpp) shows custom records and hashing.

## Exceptions and contracts

Checked invalid indices and empty removals throw `std::out_of_range`. Use `empty()` before removal in normal control flow. Exceptions report contract violations or failures; they should not replace a loop condition.

Strong exception safety means an operation either succeeds or leaves its logical state unchanged. Basic safety means invariants and resource ownership remain valid, but values may have changed. No-throw means an operation cannot emit an exception. The library does not promise a universal strong guarantee; read [the detailed boundaries](design.md#exception-safety).

## Big-O in context

O(1) means the number of structural steps does not grow with the number of elements. It does not mean “one CPU instruction.” Comparing long strings, allocating nodes, cache misses, and hash computation still cost time. An O(n) contiguous scan can beat a pointer-heavy alternative for small inputs. Use complexity to understand growth, then measure a representative workload.
