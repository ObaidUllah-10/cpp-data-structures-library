# Graphs and connectivity

[Paths example](../examples/07_graph_paths.cpp) · [Kruskal example](../examples/09_connectivity.cpp) · [Dependency scheduler](../examples/11_dependency_scheduler.cpp)

## Representation and conventions

[Graph](../include/cppds/graph.hpp) uses an adjacency list: one vector of outgoing edges per vertex. Vertices are numbered `[0, vertex_count)`. Each edge has a destination and a signed `long long` weight. Construction fixes the number of vertices.

`Graph(n)` is undirected; `Graph(n,true)` is directed. An undirected edge is stored in both directions, except a self-loop is stored once. Parallel edges and self-loops are allowed. Edge insertion validates both endpoints. Vertex insertion and edge deletion are outside this teaching API.

```cpp
cppds::Graph network(4);       // Undirected.
network.add_edge(0, 1, 5);
network.add_edge(1, 2, 2);
auto costs = network.dijkstra(0);
// costs[2] holds 7; costs[3] is std::nullopt.
```

Each algorithm uses local working state, so running one does not leave visited flags that affect another.

## Breadth-first search

BFS uses a queue and marks a vertex when it is discovered. It explores distance layers in terms of edge count. `bfs(start)` returns reachable vertices in visitation order; it does not walk disconnected components automatically. Neighbors are considered in insertion order.

`shortest_path(start,target)` records each discovered vertex's parent and reconstructs a path. A missing path is `nullopt`, while the path from a vertex to itself contains that one vertex. This routine minimizes **the number of edges** and ignores edge weights.

Consider `0 -> 1` costing 100 and `0 -> 2 -> 1` costing 1 + 1. BFS chooses the one-edge route. The cheapest weighted route is the two-edge route, so BFS is the wrong algorithm for that question.

## Depth-first search

`dfs(start)` uses an explicit stack to avoid recursive depth limits. It pushes adjacency entries in reverse order so earlier inserted neighbors are explored first. A vertex is recorded only when first popped; duplicate pending entries are possible. The traversal is O(V+E) time and can use O(V+E) working space.

DFS order is not a shortest-path guarantee. This implementation returns an order, not discovery/finish timestamps or an edge classification.

## Dijkstra

Dijkstra settles candidates in increasing tentative cost using a min-priority queue. When a better cost is found, it pushes a new entry; obsolete entries are skipped later. This is the lazy-entry approach, without heap decrease-key handles.

`dijkstra(start)` returns a vector of `optional<long long>`. `nullopt` means unreachable; a valid distance may equal `LLONG_MAX`, so that number is not used as an “infinite” sentinel.

All stored edges, including those in disconnected components, are checked for negative weights. Negative weights throw `invalid_argument`. Before adding a weight, the algorithm checks for overflow and throws `overflow_error` if an explored candidate cannot be represented. It deliberately rejects any overflowing explored candidate, even if another route might eventually make that candidate irrelevant.

For negative weights, study Bellman–Ford instead. It is not implemented in the public library. Tests use a small independent Floyd–Warshall reference with bounded weights to validate Dijkstra on random directed graphs.

## Topological sorting

For a directed acyclic graph, a topological ordering puts every edge's source before its destination. Kahn's algorithm counts incoming edges, processes zero-indegree vertices, and removes their outgoing contributions.

`topological_sort()` returns `nullopt` when a directed cycle prevents all vertices from being processed. An empty directed graph returns a present empty ordering. An undirected graph throws `invalid_argument`. A DAG can have multiple valid orders; tests check edge constraints rather than assuming a unique answer.

The [dependency scheduler](../examples/11_dependency_scheduler.cpp) demonstrates a cycle introduced by making packaging a prerequisite of compilation.

## Disjoint set / union-find

[DisjointSet](../include/cppds/disjoint_set.hpp) maintains a partition of `[0,n)` into components. Each component has a root. `find` follows parent links and performs path halving, shortening future searches. `unite` attaches the smaller component under the larger and returns whether two components were actually merged.

`components()` reports the number of groups; `component_size(i)` reports the group size containing `i`. Root IDs are implementation details and may change after a union. `find` and `connected` can modify parent links, so they are not `const` operations here.

Union by size plus path compression gives amortized O(alpha(n)) operations. This is extremely slow-growing but is not mathematically the same as a strict worst-case O(1) guarantee.

## Kruskal's algorithm as composition

The example sorts weighted edges, accepts an edge only when `unite` joins different components, and sums accepted weights. For a connected undirected graph, this yields a minimum spanning tree. For disconnected input, the same process produces a minimum spanning forest. Sorting dominates at O(E log E).

Union-find answers “are these vertices connected?” It does not provide a route, a shortest path, or general edge deletion. Use a graph traversal when you need those details.
