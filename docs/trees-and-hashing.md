# Trees, heaps, hashing, and prefixes

[Tree example](../examples/05_trees_and_heap.cpp) · [Lookup example](../examples/06_hashing_and_trie.cpp) · [API](api.md)

## Binary search tree

Source: [binary_search_tree.hpp](../include/cppds/binary_search_tree.hpp).

Each node partitions its descendants: smaller keys go left, larger keys go right. Equivalent keys are rejected, so `insert` returns `false` for a duplicate. Equivalence is defined by the comparator, not necessarily by `operator==`.

```text
       8
      / \
     4  12
       /  \
      10  14
```

Searching follows one branch per comparison. Inorder traversal visits left subtree, node, then right subtree, producing comparator order.

Deletion has three cases: no child, one child, or two children. With two children, the implementation extracts the smallest node from the right subtree and transplants it. It moves ownership links rather than assigning a replacement key. The value type therefore does not need copy assignment for erase.

Sorted insertion creates a chain, so the worst-case height is n and operations become O(n). Search, insertion, traversal, and teardown are iterative to avoid recursion proportional to a degenerate tree's height. This tree is useful for learning that “binary search tree” does not automatically imply logarithmic operations.

## AVL tree

Source: [avl_tree.hpp](../include/cppds/avl_tree.hpp).

An AVL tree maintains the same ordering plus a balance invariant: the heights of a node's two subtrees differ by at most one. Nodes cache their heights. Insertion and deletion update heights on the path back to the root, rotating links when needed.

| Heavy pattern | Repair |
| --- | --- |
| Left child, left grandchild (LL) | Right rotation |
| Right child, right grandchild (RR) | Left rotation |
| Left child, right grandchild (LR) | Rotate left child left, then node right |
| Right child, left grandchild (RL) | Rotate right child right, then node left |

```text
    3                  2
   /     rotate       / \
  2       right      1   3
 /
1
```

Rotations preserve inorder ordering. The balance invariant bounds height by O(log n). After deletion, a repair may be needed at several ancestors, including after removing an inorder successor.

`height()` reads the cached root height. `is_balanced()` traverses the tree and checks every height/balance factor; it is an O(n) diagnostic, not part of a normal lookup. Tests separately verify sorted ordering against `std::set`.

The two tree types are deliberately neither copyable nor movable in this version. Traversal returns an independent vector. Use standard associative containers when you need a full iterator and value-semantics interface.

## Binary heap

Source: [binary_heap.hpp](../include/cppds/binary_heap.hpp).

A heap guarantees a priority relationship between parents and children; it does not sort siblings or the whole array. For index `i`, children are `2*i+1` and `2*i+2`; a non-root parent is `(i-1)/2`.

Insert appends and sifts upward. Remove swaps the root with the final element, removes the final element, then sifts the new root downward. Building from a vector sifts down internal nodes from the bottom, taking O(n), rather than inserting n items individually in O(n log n).

The custom comparator means “comes before in priority,” so `BinaryHeap<int>` is a **min-heap**. `BinaryHeap<int,std::greater<int>>` is a max-heap. This differs from the default `std::priority_queue` convention. Tied items are not stable; if ties need arrival order, include a sequence number in the ordering key.

## Separate-chaining hash map

Source: [hash_map.hpp](../include/cppds/hash_map.hpp).

The hash selects a bucket by `hash(key) % bucket_count`. Each bucket is a standard list of key/value pairs. The library implements bucket selection, equality lookup, growth, replacement, and erasure; `std::list` handles node storage.

```text
bucket 0: (key A, value) -> (key C, value)
bucket 1: empty
bucket 2: (key B, value)
```

Before adding a new key when the load factor reaches 1, the table doubles its bucket count and copies entries into their new buckets. Existing values remain intact if this rebuild fails. A successful rebuild invalidates pointers to the old entries. This differs from standard unordered-container pointer stability across rehash.

`insert_or_assign` returns `true` for a newly inserted key and `false` for an update. `find` returns a pointer or null; `at` throws for a missing key. There is no `operator[]`, making accidental insertion during a lookup less likely in teaching code.

Keys and values must be copyable for rehash. Hash and equality functions must agree: equal keys produce the same hash. Hash collisions are legal; the tests intentionally place every key in one bucket to verify correctness in the worst case.

## Byte trie

Source: [trie.hpp](../include/cppds/trie.hpp).

A trie follows one byte transition at a time. Storing `car`, `cart`, and `cat` shares the `ca` prefix. A terminal flag distinguishes a complete word from a prefix. The root can be terminal, so the empty string is supported.

Nodes live in a vector and refer to children by stable indices. Each node's ordered map stores only existing byte transitions. A live-word count per subtree lets `starts_with` distinguish a live prefix from a path left behind after erasure.

Erase clears a terminal flag and decreases live counts; it does not reclaim nodes. Reinsertions can reuse paths. `clear` releases the accumulated trie and creates a fresh root. Prefix operations process bytes, not Unicode code points, case folding, or linguistic collation. UTF-8 strings can be stored, but this is not a Unicode-aware text-search engine.

The API supports exact membership and prefix existence, not prefix enumeration or ranking. Those are useful [extension exercises](exercises.md).
