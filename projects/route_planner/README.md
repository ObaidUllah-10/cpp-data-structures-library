# Weighted route planner

[All projects](../README.md) · [Logic](route_planner.hpp) · [CLI](main.cpp) · [Expected demo output](../../tests/expected/project_route_planner.txt)

Find the cheapest route between named places and print the actual stops. This project combines the custom hash map for name lookup, adjacency-list graph storage, and custom min-heap for Dijkstra's frontier.

## Run

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -I include projects/route_planner/main.cpp -o route_planner
./route_planner
./route_planner Office Home
./route_planner Home Island
```

Run from the repository root; use `.\route_planner.exe` in PowerShell. CMake target: `project_route_planner`.

Default output:

```text
Cheapest route: Home -> Park -> Library -> Office
Total cost: 6
```

The built-in map has `Home`, `Park`, `Library`, `Office`, and disconnected `Island`. Supply exactly two names or no arguments. An unknown name or malformed invocation exits with code 1; a known but unreachable destination prints `No route ...` and exits successfully.

## Design and contracts

`RoutePlanner` accepts a fixed collection of unique, nonempty names. `add_road(from,to,cost)` adds an undirected road; costs must be nonnegative. Parallel roads, self-loops, and zero-cost roads are allowed. Names are case-sensitive.

The reusable `cheapest_route` method returns an optional `Route {cost,stops}`. It keeps predecessor IDs while relaxing edges and reconstructs the route after reaching the target. This extends the core graph API, which returns weighted distances but no weighted predecessor path. A route from a place to itself has zero cost and one stop.

Heap entries are `(cost,vertex_id)`, with stale entries skipped after better routes are discovered. Parents change only on a strict improvement, avoiding predecessor cycles along zero-cost edges. Tied cheapest routes may have different valid stop sequences; no alphabetical tie-breaking contract is promised.

Lookup has average constant hash cost per name. The search uses O(V + E + E log(E+1)) worst-case time and O(V+E) working storage for lazy heap entries. Checked addition throws if an explored candidate exceeds `long long`; it does not silently wrap. As in the core graph, even an irrelevant overflowing candidate can trigger this error.

## Validation and extensions

Tests compare random graph costs against Floyd–Warshall and verify that each reconstructed route's road costs sum to the reported cost. They also cover unknown/unreachable names, zero weights, parallel roads, source=destination, and overflow.

Try adding directed roads, reading a road file, or displaying distance versus travel-time alternatives. Negative edges require a different shortest-path algorithm. A map/geographic UI would be a separate layer over this model.
