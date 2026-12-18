# The C++ standard-library container guide

[Learning paths](learning-paths.md) · [Selection guide](complexity.md) · [Runnable examples](examples.md)

C++ comes with reusable containers and algorithms. “STL” commonly refers to the containers/iterators/algorithms part of the standard library; it is not a separate package to install. A data structure is an organization of data, a container is an interface that stores objects, and a library is a collection of reusable code.

This repository compiles as C++17. Start with the facilities below before exploring custom implementations.

## Sequence containers

| Container / header | Main property | Useful when | Watch for |
| --- | --- | --- | --- |
| `std::array<T,N>` / `<array>` | Fixed number of contiguous elements | Size known at compile time | No growth; `N` is part of the type |
| `std::vector<T>` / `<vector>` | Growable contiguous elements | General-purpose sequences and indexed access | Growth can relocate elements; middle insertion shifts a suffix |
| `std::deque<T>` / `<deque>` | Indexed sequence with efficient operations at both ends | Sliding queues and two-ended processing | Storage is segmented, not one contiguous allocation |
| `std::list<T>` / `<list>` | Doubly linked nodes | Splicing or erasing at known positions | Finding a position is linear; node allocation and pointer overhead |
| `std::forward_list<T>` / `<forward_list>` | Singly linked nodes | Forward-only linked traversal | Uses `insert_after`/`erase_after`; no `size()` member |

Run [example 01](../examples/01_std_sequences.cpp). A linked list does not make arbitrary insertion O(1) if you first search O(n) to find the position. `std::string` is also a useful contiguous character sequence, although it is documented separately from these container templates.

## Associative containers

| Container family | Key behavior | Ordering | Typical lookup |
| --- | --- | --- | --- |
| `std::set`, `std::map` | Unique keys | Comparator order | O(log n) |
| `std::multiset`, `std::multimap` | Repeated equivalent keys allowed | Comparator order | O(log n), plus the number of returned matches |
| `std::unordered_set`, `std::unordered_map` | Unique keys | Unspecified iteration order | Average O(1), worst O(n) |
| `std::unordered_multiset`, `std::unordered_multimap` | Repeated equivalent keys allowed | Unspecified iteration order | Average O(1) to locate a group, plus returned matches |

Ordered containers need `<set>` or `<map>`; unordered ones need `<unordered_set>` or `<unordered_map>`. A set stores keys; a map associates keys with values. Ordered containers have logarithmic operation guarantees; do not assume the standard mandates a specific tree implementation.

Run [example 02](../examples/02_std_associative.cpp). `map[key]` and `unordered_map[key]` insert a missing key with a value-initialized value. Use `find` for a lookup that must not insert, or `at` when absence should throw. C++17 associative containers do not have the C++20 `contains` member, so examples use `find`/`count`.

Equivalent keys must have equal hash values. Different keys may have equal hashes: collision handling is part of a hash table's job. Never write tests that assume a particular unordered iteration order.

## Adaptors

Adaptors restrict an underlying container's interface to enforce an access pattern.

| Adaptor | Access | Default storage | Read / remove |
| --- | --- | --- | --- |
| `std::stack` | Last in, first out | `std::deque` | `top()` / `pop()` |
| `std::queue` | First in, first out | `std::deque` | `front()` / `pop()` |
| `std::priority_queue` | Highest priority first | `std::vector` with a heap | `top()` / `pop()` |

`pop()` removes an item and returns `void`; read it first if you need it. These standard adaptors do not provide general iteration. Check `empty()` before reading/removing the top/front. Unlike our checked teaching containers, calling these standard operations on an empty container violates their preconditions.

## Iterators and algorithms

An iterator describes a position. `[begin,end)` includes the first position and excludes the last. `end()` is a sentinel position, not an element to dereference.

| Algorithm | Requirement | Common mistake |
| --- | --- | --- |
| `std::find` | Input iterators, equality | Assuming it needs sorted input |
| `std::sort` | Random-access iterators, strict ordering | Passing list iterators; use `list.sort()` instead |
| `std::lower_bound` | Range partitioned by the predicate (normally sorted) | Searching unsorted data; using a comparator different from sorting |
| `std::binary_search` | Appropriately sorted/partitioned input | Expecting a position rather than a Boolean result |
| `std::remove_if` | Writable forward range | Assuming it changes the container's size |
| `std::unique` | Adjacent equal groups | Assuming it removes separated duplicates without sorting/grouping |
| `std::accumulate` | Input range and initial accumulator | Choosing `0` when a `long long` accumulator (`0LL`) is needed |

`lower_bound` uses logarithmically many comparisons, but non-random-access iterators can require linear iterator movement. Prefer an ordered container's member `lower_bound` to the generic algorithm on its iterators.

Run [example 03](../examples/03_std_adaptors_algorithms.cpp) for sorting, deduplication, filtering, transformation, and accumulation.

## Invalidation: when saved positions stop working

Keep these common cases in mind; consult the exact operation's contract for less common mutations:

- Vector reallocation invalidates all pointers, references, and iterators into its old allocation. Without reallocation, insertion invalidates positions at/after the insertion point, including the old end.
- Vector erase invalidates positions at/after the erased position.
- List insertion preserves existing element positions; erasure invalidates positions to erased elements.
- Unordered-container rehash invalidates iterators, while references/pointers to non-erased elements remain valid.
- Ordered-container insertion preserves existing element positions; erasure invalidates erased-element positions.
- Deque rules depend on which operation and position are involved. Do not extrapolate vector or list rules to it.

The [standard container reference](https://en.cppreference.com/cpp/container) collects operation-specific requirements and invalidation tables. Our custom types have separate, often simpler [contracts](design.md#reference-and-iterator-invalidation).

## Facilities beyond the C++17 examples

C++20 adds `std::span`, a non-owning view of contiguous elements, plus ranges facilities. C++23 adds `std::flat_map` and `std::flat_set`, ordered adaptors based on sequence storage. They are useful follow-up topics; they are not required by this project and compiler/library support must be checked. See the [container reference](https://en.cppreference.com/cpp/container) and the [ecosystem guide](ecosystem.md).
