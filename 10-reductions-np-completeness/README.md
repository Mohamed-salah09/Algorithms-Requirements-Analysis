# 10: Reductions & NP-Completeness

Files: [`sat.cpp`](sat.cpp) · [`three_sat_to_independent_set.cpp`](three_sat_to_independent_set.cpp) · [`independent_set_to_vertex_cover.cpp`](independent_set_to_vertex_cover.cpp) · [`clique_independent_set.cpp`](clique_independent_set.cpp) · [`hamiltonian_cycle_to_tsp.cpp`](hamiltonian_cycle_to_tsp.cpp) · [`subset_sum.cpp`](subset_sum.cpp)

This folder covers weeks 12–13 of the course outline (reductions and NP-completeness), building on the P and NP material in folder 09.

## Polynomial-time reduction
`A ≤p B`: transform any input of problem A into an input of problem B in polynomial time, keeping the yes/no answer the same.

It means **B is at least as hard as A**. If B is in P then A is in P. Conversely, if A is hard, B is hard.

## NP-hard and NP-complete
- **NP-hard**: every problem in NP reduces to it.
- **NP-complete**: NP-hard **and** itself in NP.
- **Cook–Levin theorem**: SAT is NP-complete. Every other NP-complete proof starts from it.
- If any NP-complete problem is in P, then P = NP.

### How to prove a problem X is NP-complete
1. Show X is in NP (give a polynomial-time verifier).
2. Pick a known NP-complete problem Y.
3. Reduce **from Y to X** (not the other way round).
4. Prove Y's answer is yes **if and only if** X's answer is yes. Both directions are required.

## The reduction chain in this folder

```
SAT → 3-SAT → Independent Set ⇄ Vertex Cover
                    ⇅
                  Clique

Hamiltonian Cycle → TSP          Subset Sum (the number-problem example)
```

## 1. SAT (`sat.cpp`)
Given a CNF formula (AND of clauses, each an OR of literals), is there a true/false assignment making it true? Literals are encoded `+v` and `-v`.

- `verify`: check every clause has a true literal. Polynomial, which is why SAT is in NP.
- `bruteForce`: try all `2ⁿ` assignments.
- `dpll`: backtracking with **unit propagation** (a clause with one unassigned literal forces that literal). Still exponential in the worst case, but far faster in practice, and the idea behind real SAT solvers.

The test compares all three on 2000 random formulas.

## 2. 3-SAT → Independent Set (`three_sat_to_independent_set.cpp`)
For a formula with `m` clauses, build a graph:
- 3 vertices per clause, one per literal, joined in a **triangle** (so at most one literal per clause is chosen).
- An edge between every vertex for `x` and every vertex for `¬x` in different clauses (so choices never contradict).

**The formula is satisfiable ⇔ the graph has an independent set of size `m`.**
- (⇒) Pick one true literal from each clause. They are pairwise non-adjacent.
- (⇐) An independent set of size `m` has exactly one vertex per clause and no `x`/`¬x` pair. Set those literals true.

## 3. Independent Set ⇄ Vertex Cover (`independent_set_to_vertex_cover.cpp`)
- **Independent set**: vertices with no edges between them. **Vertex cover**: vertices touching every edge.
- `S` is independent exactly when `V − S` is a vertex cover.
- So "independent set of size ≥ k?" equals "vertex cover of size ≤ n − k?". The reduction only changes `k`.

On a 5-cycle: largest independent set 2, smallest vertex cover 3.

## 4. Clique ⇄ Independent Set (`clique_independent_set.cpp`)
A clique is a set of pairwise-adjacent vertices. Complementing the graph (swap edges and non-edges) turns cliques into independent sets and back:
**`S` is a clique in G ⇔ `S` is an independent set in the complement of G.**
The reduction is `O(n²)`.

## 5. Hamiltonian Cycle → TSP (`hamiltonian_cycle_to_tsp.cpp`)
Make a **complete** graph on the same vertices with weight 1 for edges that exist in G and weight 2 for the rest.
**G has a Hamiltonian cycle ⇔ the new graph has a tour of cost ≤ n.** A tour of cost exactly `n` must use only weight-1 edges, i.e. only real edges of G.

## 6. Subset Sum (`subset_sum.cpp`)
Is there a subset of the numbers that sums to exactly `T`?
- NP-complete, and `verify` is polynomial.
- The DP (`dpSolve`, same shape as 0/1 knapsack) runs in `O(nT)`. That does **not** put it in P: the input size is the number of bits of `T`, so `T` itself can be exponential in the input size. This is called **pseudo-polynomial** time.
- The same remark applies to 0/1 knapsack's `O(nW)`.

## Summary table

| Problem | In NP? | Verify | Best known exact solving |
|---|---|---|---|
| SAT / 3-SAT | yes | check each clause | exponential (DPLL in practice) |
| Independent Set / Clique / Vertex Cover | yes | check the set | exponential |
| Hamiltonian Cycle / TSP | yes | check the tour | exponential |
| Subset Sum | yes | add the numbers | pseudo-polynomial `O(nT)` |

## Test yourself
1. Why must you reduce *from* the known NP-complete problem *to* the new one?
2. Is `O(nW)` knapsack a polynomial-time algorithm?

<details><summary>Answers</summary>

1. A reduction `Y ≤p X` shows X is at least as hard as Y. Going the other way would only show X is no harder than Y, which proves nothing about X's hardness.
2. No. It is polynomial in the value `W`, not in the input length (the bits of `W`), so it is pseudo-polynomial.
</details>
