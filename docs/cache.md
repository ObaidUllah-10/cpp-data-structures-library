# LRU cache: composing structures

[Source](../include/cppds/lru_cache.hpp) · [Runnable example](../examples/10_lru_cache.cpp) · [API](api.md)

A least-recently-used cache keeps a limited number of key/value pairs. When a new key arrives at capacity, it evicts the entry that has gone longest without a successful `get` or `put`.

Two structures cooperate:

```text
hash index: key -> list iterator

most recent                          least recent
front -> [ key 3 ] <-> [ key 1 ] <-> [ key 2 ] <- back
```

The standard list preserves element iterators when a node is spliced to the front. The standard unordered map finds a node by key. This example teaches composition; it does not reimplement the underlying list and hash table.

## Operations

- `get(key)` returns a value pointer or null. A hit moves the entry to the front.
- `peek(key)` observes a value without changing recency. It is a const operation.
- `put(key,value)` inserts or replaces an entry and marks it most recent.
- `erase(key)` removes a specific entry and returns whether it existed.
- `clear()` removes all entries, retaining the configured capacity.

With capacity two: put A, put B, get A, put C. A was refreshed, so B is evicted. A `peek(A)` would not refresh it; substituting peek for get changes which key is evicted.

Capacity is measured in entries, not bytes, and cannot be changed through this API. Capacity zero stores nothing. Construction reserves hash buckets for the configured capacity plus one temporary entry. This makes it possible to insert successfully before evicting an existing entry, while keeping the victim's map iterator valid.

## Ownership and invalidation

The list owns entries. The map stores iterators into that same list. Default memberwise copying would copy the entries but leave the copied index pointing into the original list. This version explicitly disables copy and move rather than presenting an incomplete value-semantics contract.

Pointers returned by get/peek survive a recency splice, but expire when their entry is erased/evicted, the cache is cleared, or the cache is destroyed. Updating a value can change its contents. Never keep a pointer across an operation that may evict its key.

For nonthrowing hash/equality and destructors, a failure while inserting a new entry rolls back the provisional list node. Updating an existing value has the exception behavior of that value's assignment operator. See [exception contracts](design.md#exception-safety).

## Boundaries

This is a single-threaded count-bounded cache. It has no expiry, persistence, byte accounting, admission policy, or statistics. A cache hit is not automatically a performance win if the cached result is cheaper to compute than to manage. Average operation time is O(1), subject to hash behavior; collisions can make lookup linear.

An extension exercise is to wrap the cache with hit/miss counters without changing its internal representation.
