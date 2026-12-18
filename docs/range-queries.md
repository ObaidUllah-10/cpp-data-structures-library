# Range-query structures

[Run the examples](../examples/08_range_queries.cpp) · [API](api.md)

Every public index is zero-based. Ranges are half-open: `[begin,end)` includes `begin` and excludes `end`. Thus `[2,2)` is empty and `[0,size())` covers every element. Invalid/reversed ranges throw `out_of_range`.

For `[2,4,6,8,10]`, the sum over `[1,4)` is `4 + 6 + 8 = 18`.

## Fenwick tree: incremental sums

Source: [fenwick_tree.hpp](../include/cppds/fenwick_tree.hpp).

A Fenwick tree stores partial sums over blocks whose lengths follow binary index patterns. A point increment updates O(log n) blocks, and a prefix sum combines O(log n) blocks. A range sum subtracts two prefixes.

This implementation uses a zero-based internal array. An update moves from `i` to `i | (i+1)`. Prefix traversal uses the exclusive endpoint and clears its lowest set bit. Construction from a vector propagates each block once, taking O(n).

```cpp
cppds::FenwickTree<long long> sales(std::vector<long long>{2, 4, 6, 8, 10});
sales.add(2, 3);                 // Add a delta; the third value becomes 9.
auto total = sales.range_sum(1, 4); // 21
```

`add` is an increment, not assignment. To replace a value, determine its current value and add the difference. `prefix_sum(0)` and empty valid ranges return `T{}`. `T` must have a zero identity, addition, and subtraction with the intended algebra; this is a sum structure, not a generic min tree.

## Segment tree: associative aggregation

Source: [segment_tree.hpp](../include/cppds/segment_tree.hpp).

Leaves hold input values, and each internal entry combines two children. An iterative 2n layout avoids recursive tree objects. `set(index,value)` replaces a leaf and recomputes its ancestors. `query(begin,end)` combines selected blocks.

The merge must be **associative**: `merge(merge(a,b),c)` equals `merge(a,merge(b,c))`. The identity must be neutral on both sides. Commutativity is not required. The query uses separate left and right accumulators to preserve left-to-right order, which is why string concatenation works.

| Aggregate | Merge | Identity |
| --- | --- | --- |
| Sum | `a + b` | `0` |
| Minimum | `min(a,b)` | Largest representable value (for bounded numeric types) |
| Maximum | `max(a,b)` | Lowest representable value |
| Product | `a * b` | `1` |
| String concatenation | `a + b` | Empty string |

Floating-point addition is not exactly associative; regrouping can change rounding. The O(log n) query cost assumes constant-time merge/copy operations, which does not hold for arbitrarily long strings.

This implementation has point updates only. It does not implement lazy propagation or range updates. With a non-power-of-two input size, some internal blocks are arranged differently from a textbook padded layout; use `query(0,size())` for the whole aggregate, not an assumed root accessor.

## Sparse table: static min/max queries

Source: [sparse_table.hpp](../include/cppds/sparse_table.hpp).

Preprocessing builds answers for intervals of length 1, 2, 4, 8, and so on. A query chooses two blocks of the largest fitting power-of-two length; they may overlap. Combining them with min still gives the correct result because `min(x,x) = x`. This property is called idempotence.

The public type implements minimum by comparator, or maximum with `std::greater<T>`. It is not a generic sum sparse table: adding overlapping blocks double-counts values. Precomputed floor-log values let each query choose its blocks in O(1).

There are no updates. Rebuild after input changes. A query must contain at least one element; unlike sum queries, an empty minimum has no natural value and throws.

## Which one should I choose?

| Workload | Choice |
| --- | --- |
| Point increments and prefix/range sums | Fenwick tree |
| Point replacements and a custom associative merge | Segment tree |
| Many min/max queries over unchanging input | Sparse table |
| Few queries over a small sequence | A simple scan may be easier and sufficient |

Arithmetic overflow is the caller's responsibility for these generic structures. Use a type with enough range for intermediate aggregates; C++ signed overflow is not a supported wraparound policy. For unsigned values, understand the modular arithmetic you are choosing.
