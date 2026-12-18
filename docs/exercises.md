# Exercises, hints, and validation targets

[Learning paths](learning-paths.md) · [Examples](examples.md) · [Tests](testing.md)

Work on a branch. State the new operation's contract before changing code, then add a small example and tests against an independent reference model. Hints are collapsible so you can try first.

## Beginner

### 1. Count words without accidental insertion

Modify example 06 to print counts for three requested words, including one absent word, without changing map size during the reporting phase.

<details><summary>Hint and check</summary>

Use `find`, not an insertion operation. Expected: reporting a missing word shows zero/absence, and size before reporting equals size afterward.

</details>

### 2. Balanced brackets

Use `Stack<char>` to check strings containing `()[]{}`. Ignore non-bracket characters.

<details><summary>Hint and check</summary>

An opener is pushed. A closer must match the top; check empty before top. Accept `a{b[c](d)}`, reject `([)]`, `]`, and `((`. An empty input is balanced.

</details>

### 3. Queue simulation

Simulate three printer jobs. Add a fourth after processing the first. Predict the complete service order before running it.

<details><summary>Hint and check</summary>

Queue order follows insertion time: jobs 1, 2, 3, 4. Changing to a stack should visibly change the order. Do not call front/top after the last removal.

</details>

### 4. Explain growth

Print array size/capacity after each of 20 appends. Repeat after `reserve(20)`.

<details><summary>Hint and check</summary>

Capacity grows geometrically without reserve; reserve avoids subsequent growth for these appends. It does not create 20 live elements. Verify that size starts at zero in both cases.

</details>

## Intermediate

### 5. Add a list iterator

Design forward iteration for mutable and const lists. Support range-for and define invalidation behavior.

<details><summary>Hint and check</summary>

The iterator observes a node. Add iterator traits only if you meet their requirements. Test an empty list, const iteration, insertion stability, and comparison with `to_vector`. Do not claim random-access operations.

</details>

### 6. Range search in the BST

Return keys in `[low,high)` using comparator semantics and prune impossible subtrees.

<details><summary>Hint and check</summary>

Compare with `std::set`'s `lower_bound` range. Test empty results, missing endpoints, duplicates, and a descending comparator. Express complexity in terms of height plus returned keys.

</details>

### 7. Trie prefix enumeration

Return every live word under a prefix, with an optional result limit.

<details><summary>Hint and check</summary>

Traverse from the prefix node and emit terminal paths. Decide byte-order output and limit-zero behavior. After erasing `car` while retaining `cart`, only `cart` should appear for prefix `car`.

</details>

### 8. Weighted path reconstruction

Extend Dijkstra to return predecessor information as well as distances.

<details><summary>Hint and check</summary>

Update the predecessor only on a strict improvement. Test source=target, zero-weight edges, disconnected vertices, and parallel edges. The reconstructed edge costs must sum to the reported distance.

</details>

### 9. Sliding-window minimum

Use a standard deque of indices to report minima for windows of width k.

<details><summary>Hint and check</summary>

Keep candidate values monotonic, expiring old indices from the front. Compare to scanning every window. For `[4,2,2,5,1]` with k=3, expect `[2,2,1]`. Define behavior for k=0 or k larger than input.

</details>

## Advanced

### 10. Lazy segment-tree range increments

Add range addition and range-sum queries, with a separate pending-update array.

<details><summary>Hint and check</summary>

A full-cover increment adds `delta * segment_length` to its sum. Partial overlap must propagate pending updates. Compare thousands of mixed updates/queries against a plain vector; include negative deltas and empty ranges.

</details>

### 11. LRU deep copy

Implement independent copying without dangling cross-container iterators.

<details><summary>Hint and check</summary>

Copy list contents, then rebuild the map using iterators into the copied list. Verify recency order, independent updates, self-assignment, and rollback on a throwing value copy. A defaulted copy constructor is not sufficient.

</details>

### 12. Move-only hash values

Redesign rehash so `HashMap<int,unique_ptr<int>>` can grow without copying values.

<details><summary>Hint and check</summary>

Node transfer/splicing is one route. Plan destination buckets before mutation if hashing can throw. Document new pointer-stability guarantees and test growth, collisions, erasure, and lifetime counts.

</details>

### 13. Rollback union-find

Support undoing the latest successful merge.

<details><summary>Hint and check</summary>

Store parent/size changes on a stack. Ordinary path compression complicates rollback; consider union-by-size without compression. Compare snapshots against a small connectivity model and define what undo does after an unsuccessful merge.

</details>

### 14. Performance investigation

Extend the lookup experiment to strings, varied hit ratios, and adversarial hashes.

<details><summary>Hint and check</summary>

Generate data before timing, check answers, repeat runs, and report medians with compiler/flags/CPU. A constant hash tests collision cost, not normal average performance. Do not claim a universal winner from one workload.

</details>
