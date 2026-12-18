# Linear structures: arrays, lists, and queues

[Run the example](../examples/04_custom_linear.cpp) · [API](api.md) · [Complexity](complexity.md)

## Dynamic array

Source: [dynamic_array.hpp](../include/cppds/dynamic_array.hpp). Standard counterpart: `std::vector`.

An array stores adjacent elements. Index `i` is found by offset, so access is O(1). This implementation separates raw allocated storage from constructed objects:

```text
size = 3, capacity = 4
    live objects        raw slot
  [ 10 ][ 20 ][ 30 ]  [        ]
```

When full, `push_back` doubles capacity, allocates new storage, constructs existing elements there, and releases the old storage. `reserve(k)` requests capacity without adding elements. `clear()` destroys values but retains capacity.

The implementation uses `std::allocator` and `allocator_traits` to make lifetime explicit. It chooses copying when moving might throw and copying is available. If a copy during reserve fails, constructed temporary objects are destroyed and the old allocation is retained.

`push_back` takes its argument by value. This makes `array.push_back(array[0])` safe across reallocation: the argument is captured before old storage moves. The tradeoff is an additional copy/move compared with a production emplacement API.

`operator[]` is unchecked and requires `index < size()`. Use `at()` for checked access. Iteration is supported through pointer-based `begin`/`end`; empty storage can have null endpoints. Range-for works, but do not manually subtract these empty null endpoints. This is a reduced educational API, not a fully conforming STL contiguous container.

Trace: starting empty, append 10, 20, 30, 40, 50. Capacities become 1, 2, 4, 4, 8. Count the relocated objects and relate the total to amortized O(1) append.

## Singly linked list

Source: [linked_list.hpp](../include/cppds/linked_list.hpp). Standard counterpart: `std::forward_list` (with a different API).

```text
head owns                      next owns
  [10 | next] --> [20 | next] --> [30 | null]
                                     ^
                               tail observes
```

Each node owns the next node through `unique_ptr`. The list caches its size and a non-owning tail pointer. That gives O(1) append, unlike a singly linked list with only a head.

To erase by value, find the owning link that points at the matching node, then replace it with that node's successor. Erasing the tail also changes the cached tail pointer. `reverse()` repeatedly reverses links and makes the old head the new tail.

Copying builds an independent chain. Moving transfers the chain and resets the source. Clearing destroys nodes iteratively, preventing the call stack from growing with a long chain. `to_vector()` deliberately returns a copy for convenient inspection; it requires copyable elements and allocates O(n) output storage.

Trace `push_back(1)`, `push_back(2)`, `erase_first(2)`, `push_back(3)`. After every step, check that `tail` observes the actual final node.

## Stack and queue

Sources: [stack.hpp](../include/cppds/stack.hpp), [queue.hpp](../include/cppds/queue.hpp).

The stack adapts `DynamicArray`: push at the back, inspect the back, remove the back. The queue adapts `LinkedList`: push at the tail, inspect/remove at the head. Reusing an implementation keeps each invariant in one place.

| Structure | Insert 1, then 2, then 3 | Removal order | Typical use |
| --- | --- | --- | --- |
| Stack | Push onto the top | 3, 2, 1 | Undo history, nested processing |
| Queue | Join at the back | 1, 2, 3 | BFS frontier, work queue |

`pop()` returns `void`; read the top/front first. Empty access and pop throw `out_of_range` in these custom types.

## Circular queue

Source: [circular_queue.hpp](../include/cppds/circular_queue.hpp).

A fixed-capacity circular queue reuses slots instead of shifting elements. It tracks the first live index `head` and the live count. The next insertion slot is `(head + size) % capacity`.

```text
capacity 3, after push A,B,C; pop A; push D
physical: [ D ][ B ][ C ]
logical:        B -> C -> D
```

`std::optional<T>` marks each slot as occupied or empty without default-constructing `T`. A full `push` returns `false` and preserves existing entries; it does not overwrite the oldest item. A zero-capacity queue is both empty and full, rejects all pushes, and throws on front/pop. No modulo by zero is evaluated.

This is a bounded single-threaded queue. It is not a lock-free or concurrent queue. If you need a dynamically growing double-ended queue, use `std::deque`.

## Try it

1. Replace integers in the array with a class that logs construction/destruction.
2. Reverse an empty list and a one-element list.
3. Fill a capacity-two circular queue, remove one item, then add another. Draw both physical and logical order.
4. Implement balanced-bracket checking using the stack; test an early closing bracket and leftover open brackets.
