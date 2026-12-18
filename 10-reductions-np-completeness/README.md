# 10: Reductions & NP-Completeness

> ⚠️ **This is an addition, not from the lectures.** These are weeks 12 and 13 of the outline and no full slides were provided yet. Check this folder against the instructor's lecture when it is released.

File: [`independent_set_to_vertex_cover.cpp`](independent_set_to_vertex_cover.cpp)

## Polynomial-time reduction
`A ≤p B`: transform any input of problem A into an input of problem B in polynomial time, keeping the yes/no answer the same.

It means **B is at least as hard as A**. If B is in P then A is in P.

## NP-hard and NP-complete
- **NP-hard**: every problem in NP reduces to it.
- **NP-complete**: NP-hard **and** itself in NP.
- **Cook–Levin**: SAT is NP-complete.

### How to prove a problem X is NP-complete
1. Show X is in NP (a polynomial verifier exists).
2. Pick a known NP-complete problem Y.
3. Reduce **from Y to X** (not the other way round).
4. Prove Y's answer is yes **if and only if** X's answer is yes.

## The example in the code
- **Independent set**: vertices with no edges between them.
- **Vertex cover**: vertices that touch every edge.

`S` is independent exactly when `V − S` is a vertex cover.
So "is there an independent set of size ≥ k?" equals "is there a vertex cover of size ≤ n − k?"

`hasIndependentSet` is the reduction itself (one line), and `hasVertexCover` is a brute-force solver.

On a 5-cycle: the largest independent set is 2 and the smallest vertex cover is 3.
