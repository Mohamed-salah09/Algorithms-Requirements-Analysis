# 05: Shortest Paths (Dijkstra, Min-Heap, Bellman–Ford)

Files: [`dijkstra_array.cpp`](dijkstra_array.cpp) · [`min_heap.cpp`](min_heap.cpp) · [`dijkstra_priority_queue.cpp`](dijkstra_priority_queue.cpp) · [`bellman_ford.cpp`](bellman_ford.cpp)

## The problem
Find the smallest **total edge weight** from a source `s` to every vertex. (BFS minimizes the number of edges, not the weights.)

- `dist[v]`: the best cost found so far (starts at ∞, source = 0).
- `parent[v]`: the predecessor on that path.

## Relaxation
```cpp
if (dist[u] + w < dist[v]) { dist[v] = dist[u] + w; parent[v] = u; }
```
Update **only on strict improvement**, and change `dist` and `parent` together.

## Array-based Dijkstra
Each round: pick the closest unvisited vertex, finalize it, and relax its edges.

- `w > INF - dist[u]` guards against overflow.
- `u == -1 || dist[u] == INF` means the rest is unreachable.
- `pathTo`: follow `parent` from the target back to the source and reverse.

### Trace
`A→B 7, A→C 2, C→B 3, C→D 8, C→E 10, B→D 2, D→E 4, D→F 6, E→G 3, F→G 2`

| Iteration | Picked | A | B | C | D | E | F | G |
|---|---|---|---|---|---|---|---|---|
| 1 | A | 0 | 7 | 2 | ∞ | ∞ | ∞ | ∞ |
| 2 | C | 0 | 5 | 2 | 10 | 12 | ∞ | ∞ |
| 3 | B | 0 | 5 | 2 | 7 | 12 | ∞ | ∞ |
| 4 | D | 0 | 5 | 2 | 7 | 11 | 13 | ∞ |
| 5 | E | 0 | 5 | 2 | 7 | 11 | 13 | 14 |
| 6 | F | 0 | 5 | 2 | 7 | 11 | 13 | 14 |
| 7 | G | 0 | 5 | 2 | 7 | 11 | 13 | 14 |

Path to G: `A→C→B→D→E→G` = 14.

## Why the greedy choice is safe
When `u` has the smallest `dist`, any other route to `u` must pass through a vertex not yet finalized, which already costs at least `dist[u]`. Weights are **≥ 0**, so continuing cannot reduce it.

## Binary min-heap
- **Shape**: complete binary tree. **Order**: parent ≤ children, so the root is the minimum. (It is not fully sorted.)
- Array indices: `parent=(i−1)/2`, `left=2i+1`, `right=2i+2`.
- **Insert**: append at the end, then sift up while smaller than the parent.
- **Extract-min**: take the root, move the last leaf to the root, then sift down by swapping with the **smaller** child.
- Both are **O(log n)**.

Example: inserting 2 into `[3,6,4,9,8,7,5]` gives `[2,3,4,6,8,7,5,9]`.

### STL
`priority_queue` is a max-heap by default; `greater<>` makes it a min-heap. We store `(distance, vertex)` with the distance **first**. `pop()` returns nothing, so read `top()` before calling it.

## Priority-queue Dijkstra
- There is no decrease-key, so every improvement **pushes a new entry**.
- `if (d != dist[u]) continue;` skips outdated copies (**stale entries**).
- Example: `(7,B)` is skipped because `dist[B]` became 5.

## Complexity

| | Array | Lazy heap |
|---|---|---|
| Time | O(V²) | O((V+E) log V) |
| Space (beyond graph) | O(V) | O(V+E) |
| Best for | dense graphs | sparse graphs |

Example: `V=1000, E≈500,000` favors the array; `V=100,000, E=300,000` favors the heap.

## Negative weights
`S→A 3, S→B 4, B→A −2, A→C 1`

Dijkstra finalizes `A=3` too early and reports `C=4`; the truth is `A=2, C=3`.

## Bellman–Ford
- No finalization: **V−1** passes over **all** edges.
- Why V−1? A shortest simple path has at most `V−1` edges, and each pass guarantees one more edge of progress.
- One extra pass: if anything still improves, there is a **negative cycle**.
- Time **O(VE)**.

> The lecture explains the idea of Bellman–Ford and says the full implementation comes in the next lecture, which is not in the provided files. The code here is an addition based on that idea.

| | Dijkstra | Bellman–Ford |
|---|---|---|
| Negative weights | No | Yes |
| Detects negative cycles | No | Yes |
| Time | O((V+E) log V) | O(VE) |

## Test yourself
Why can't currency conversion (weights `−log(rate)`) use Dijkstra?

<details><summary>Answer</summary>

The weights can be negative. Use Bellman–Ford.
</details>
