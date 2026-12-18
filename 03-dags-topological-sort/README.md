# 03: DAGs & Topological Sorting

Files: [`topological_sort_kahn.cpp`](topological_sort_kahn.cpp) · [`topological_sort_dfs.cpp`](topological_sort_dfs.cpp) · [`validate_ordering.cpp`](validate_ordering.cpp)

## Concepts
- An arrow `u → v` means "`u` must finish before `v`".
- **DAG** = Directed Acyclic Graph: a directed graph with no directed cycle.
- **Topological order**: an ordering of the vertices where, for every edge `u → v`, `u` comes before `v`.
- An order exists **if and only if** the graph is a DAG, and there is usually more than one valid order.

Graphs are stored as **adjacency lists**: `g[u]` lists every `v` with an edge `u → v`.

## Validating an order: `isValidOrder`
Record each vertex's position in `pos`, then for every edge check `pos[u] < pos[v]`. One violated edge makes the order invalid.

## Kahn's algorithm (build from the front)
1. Compute the **in-degree** (number of incoming arrows) of every vertex.
2. Put every vertex with in-degree 0 in the queue.
3. Dequeue `u`, append it to the order, and decrement each neighbour's in-degree. Any that reaches 0 is enqueued.
4. If `order.size() < V`, **there is a cycle**.

### Trace: graph K (`5→0, 5→2, 4→0, 4→1, 2→3, 3→1`)

| After processing | Queue | Ordering |
|---|---|---|
| start | 4, 5 | none |
| 4 | 5 | 4 |
| 5 | 0, 2 | 4 5 |
| 0 | 2 | 4 5 0 |
| 2 | 3 | 4 5 0 2 |
| 3 | 1 | 4 5 0 2 3 |
| 1 | empty | 4 5 0 2 3 1 |

### FIFO or smallest label?
There are two versions in the code:
- `kahn`: ordinary queue, **O(V+E)**.
- `kahnSmallestFirst`: min-heap that always picks the smallest available vertex, **O((V+E) log V)**.

The orders differ: on graph D the second version gives `A B C D F E`, matching the slides. If an exam says "smallest available label first", use that rule.

## DFS-based (build from the back)
Each vertex has one of three states:

| State | Meaning |
|---|---|
| `UNVISITED` | not reached yet |
| `VISITING` | on the current recursion path |
| `FINISHED` | all neighbours done |

- An edge to a `VISITING` vertex is a **back edge**, which means a cycle.
- An edge to a `FINISHED` vertex is fine.
- A vertex is appended to `finish` **when it finishes**, not when discovered, and the list is **reversed** at the end.
- The outer loop in `topologicalSort` handles disconnected parts.

**Why reversing works:** for any edge `u → v` in a DAG, `v` finishes before `u`, so after reversal `u` comes first.

### Trace: graph D (`A→B, A→C, B→D, C→D, D→E, F→E`)
Finishing order: `E D B C A F`, reversed: **`F A C B D E`**

## Comparison

| | Kahn | DFS |
|---|---|---|
| Idea | Peel off in-degree 0 vertices | Reverse the finishing order |
| Data structures | queue + in-degree array | recursion + state array |
| Cycle detection | processed count < V | edge to a VISITING vertex |
| Time / aux space | O(V+E) / O(V) | O(V+E) / O(V) |

## Test yourself
If Kahn stops with vertices left over, are they all on a cycle?

<details><summary>Answer</summary>

No. Some may be descendants of a cycle that are just waiting on it.
</details>
