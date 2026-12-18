# 04: Strongly Connected Components (Kosaraju)

File: [`kosaraju.cpp`](kosaraju.cpp)

## Definitions
- **Mutually reachable**: there is a path `u ⇝ v` and a path `v ⇝ u`.
- **SCC**: a **maximal** set of vertices in which every vertex can reach every other.
- A single vertex can be an SCC by itself.
- **Weakly connected** means connected when edge directions are ignored. `a→b→c` is weakly connected but has 3 SCCs.

## The lecture graph G
`A→B, B→C, C→A, B→E, C→D, D→E, E→F, F→D, F→G, G→H, H→G`

SCCs: `{A,B,C}` · `{D,E,F}` · `{G,H}`

## Kosaraju: three steps
1. **`finishDFS`** on G: append each vertex to `order` when it finishes.
2. **`transpose`**: reverse every edge. The SCCs do not change.
3. **`collectDFS`** on Gᵀ, taking vertices from `order` **last to first**. Each new DFS tree is one SCC.

### Why it works
The last vertex to finish lies in a **source SCC** of the original graph. After reversing the arrows that SCC becomes a **sink**, so the DFS cannot leave it. Every later SCC has outgoing arrows only into regions already visited, which are skipped.

### Trace
- First pass from A: finishing order `H G F E D C B A`.
- Second pass in the order `A B C D E F G H`:
  - from A: `A → C → B` gives `{A,B,C}`
  - from D: `D → F → E` gives `{D,E,F}`
  - from G: `G → H` gives `{G,H}`

## Condensation graph: `condensation`
- Each SCC becomes one vertex (`id[v]` is the component number).
- Internal edges are removed and parallel edges merged (hence the `set`).
- G becomes `S1 → S2 → S3`.
- It is **always a DAG**: a cycle between components would have merged them into one. So you can topologically sort it, and Kosaraju already outputs the components in that order.

## Complexity
- Time **O(V+E)** (two DFS passes plus building the transpose).
- Memory: both graphs O(V+E); visited, order and stack O(V).

## Application
Circular imports between modules: any SCC with more than one module (or a module importing itself) is a circular dependency.

## Test yourself
Graph `1→2, 2→1, 2→3, 3→4, 4→5, 5→3`: what are the SCCs?

<details><summary>Answer</summary>

`S1={1,2}` and `S2={3,4,5}`, with `S1 → S2`.
</details>
