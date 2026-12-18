# 06: Greedy & Minimum Spanning Trees

Files: [`coin_change.cpp`](coin_change.cpp) · [`activity_selection.cpp`](activity_selection.cpp) · [`kruskal.cpp`](kruskal.cpp) · [`prim.cpp`](prim.cpp)

## Greedy
Take the best choice **now** and never go back. It is correct only when the problem has:
1. **Greedy-choice property**: some optimal solution contains the greedy choice.
2. **Optimal substructure**: what remains is the same problem, smaller.

### A case where it fails
Coins `{1,3,4}` and amount 6: greedy gives `4+1+1` (3 coins) but the optimum is `3+3`. `optimalCoins` solves it with DP for comparison.

## Activity selection
Choose the maximum number of non-overlapping activities in one room.
1. Sort by **finish time**.
2. Take the first.
3. Take any activity with `start >= lastFinish`.

The activity that finishes earliest leaves the most room for the rest. **O(n log n)**.

`A1(1,4)` ✓ · A2, A3 ✗ · `A4(5,7)` ✓ · A5–A7 ✗ · `A8(8,11)` ✓ gives **{A1, A4, A8}**.

## Minimum spanning tree
- **Spanning tree**: connects all vertices with no cycles, using `V−1` edges.
- **MST**: the spanning tree of smallest total weight (undirected, connected, weighted graph).
- **Cut property**: the cheapest edge crossing any cut is safe to include in an MST.
- If all weights are distinct, the MST is **unique**.
- **MST ≠ shortest-path tree**: the MST path `A–B–C` costs 7, while the direct edge `AC` costs 5.

## The lecture graph
`FG=1, EF=2, BC=3, AB=4, AC=5, BD=8, CD=9, CE=10, DE=11, DF=12`

## Kruskal
Sort the edges and take the cheapest one that **does not create a cycle**.

**DSU (disjoint set union):**
- `find(x)`: the group representative, with **path compression**.
- `unite(a,b)`: merges groups (**union by size**), returning `false` if they were already the same group (a cycle).

| Edge | Decision | Total |
|---|---|---|
| FG, EF, BC, AB | ✓ | 1, 3, 6, 10 |
| AC | ✗ cycle | 10 |
| BD | ✓ | 18 |
| CD | ✗ cycle | 18 |
| CE | ✓ (6 edges, done) | **28** |

**O(E log E)**, dominated by sorting.

## Prim
Grow **one tree** from a start vertex, each time adding the cheapest edge from inside the tree to outside.
- The queue holds `(weight, from, to)`.
- `if (inTree[v]) continue;` skips edges with both ends inside.

From A: `AB(4) → BC(3) → BD(8) → CE(10) → EF(2) → FG(1)` = **28**

## Comparison

| | Kruskal | Prim |
|---|---|---|
| Choice | Cheapest safe edge anywhere | Cheapest edge leaving the tree |
| Start | Sort all edges | A chosen vertex |
| Data structure | DSU | priority queue |
| Growth | Many pieces merge | One tree grows |
| Time | O(E log E) | O(V²) with a matrix, O(E log V) with a heap |

## Applications
Fiber networks between campus buildings, sensor networks, water pipes.

## Test yourself
Which algorithm for each task: most meetings in one room, connect offices with the least cable, fastest route between two offices?

<details><summary>Answer</summary>

Activity selection, Kruskal or Prim, Dijkstra.
</details>
