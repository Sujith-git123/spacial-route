# Spatial Route: Contraction Hierarchies Routing Engine (C++)

A high-performance spatial shortest-path routing engine implemented in C++ utilizing the **Contraction Hierarchies (CH)** acceleration framework combined with spatial indexing structures. This engine optimizes network preprocessing and online query execution to achieve sub-millisecond route computations.

## Core Architectural Highlights

### 1. Cache-Friendly Forward Star Layout
Traditional pointer-based adjacency lists introduce significant memory fragmentation and double-indirection. This engine flattens the graph topology into a **Forward Star Graph** representation. A counting-sort-based preprocessing pipeline arranges all outgoing edges contiguously in memory, ensuring maximum CPU L1/L2 cache line utilization and minimizing cache misses during intensive edge relaxation loops.

### 2. Spatial Indexing via Quadtree
To efficiently handle geometric coordinate lookups and point-location queries, the engine integrates a custom **Quadtree** index alongside a dedicated structural spatial layout. This allows the system to map geographic coordinates to nearest network nodes in logarithmic time before routing.

### 3. Amortized Preprocessing via Lazy Updates
A naive node contraction loop updates all remaining nodes globally on every iteration, leading to an expensive $O(V^2)$ bottleneck. This engine implements a **Lazy Priority-Queue Update Strategy**. Exploiting spatial locality, node edge-differences are recomputed *on-demand* only when they reach the top of the priority queue, dropping preprocessing runtimes by orders of magnitude.

### 4. Bounded Dijkstra Witness Searching
During the node contraction phase, localized, hop-bounded forward Dijkstra searches evaluate alternative paths between incoming and outgoing neighbors. If a shorter or equal path (a "witness") exists without traversing the candidate node, shortcut injection is safely skipped, maintaining structural graph sparsification.

### 5. Upward-Restricted Bidirectional Query & Node-Skeleton Unpacking
The online routing module runs an upward-restricted bidirectional Dijkstra search, exploring only higher-ranked nodes to truncate the search space into a tiny directed acyclic graph (DAG). To reconstruct the path without direction-inversion bugs introduced by backward search trees, the router builds a top-level node milestone skeleton and recursively expands nested shortcuts in strict geographical order.

---

## Project Structure

```text
SPACIAL-ROUTE/
├── include/           # Header files (Core memory layouts & algorithms)
│   ├── Graph.h        # Forward Star data structure & edge layouts
│   ├── NodeOrdering.h # Priority heuristics & witness search mechanics
│   ├── Router.h       # Bidirectional search & node-skeleton unpacker
│   ├── Quadtree.h     # Spatial indexing optimization
│   └── Points.h       # Coordinate mapping primitives
├── src/               # Implementation files
│   └── main.cpp       # Preprocessing orchestration and query interface
├── README.md
└── .gitignore