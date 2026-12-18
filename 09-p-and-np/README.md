# 09: Understanding P and NP

Files: [`knapsack_verify_vs_solve.cpp`](knapsack_verify_vs_solve.cpp) · [`hamiltonian_cycle.cpp`](hamiltonian_cycle.cpp)

## Basics
- A **problem** says what is wanted. An **algorithm** says how to get it.
- **Polynomial** `O(nᵏ)`: considered efficient in theory. **Exponential** `O(2ⁿ)`: every extra item doubles the work.
- `n¹⁰⁰` is still polynomial; in `2ⁿ` the `n` is in the exponent.

| n | n³ | 2ⁿ |
|---|---|---|
| 10 | 1,000 | 1,024 |
| 30 | 27,000 | ~10⁹ |
| 50 | 125,000 | ~10¹⁵ |

## Optimization vs decision
- **Optimization**: find the best solution.
- **Decision**: answer yes or no.
- Conversion: add a threshold `K`. ("Shortest distance?" becomes "Is there a path of cost ≤ 10?")

**P and NP are defined for decision problems only.**

## P
Problems solvable in polynomial time by a deterministic algorithm. Examples: searching a list, path existence (BFS/DFS), a path of cost ≤ K with non-negative weights (Dijkstra), cycle detection.

## NP
Every **yes** instance has a polynomial-size **certificate** that can be **verified** in polynomial time.

> NP stands for **Nondeterministic Polynomial**, not "Not Polynomial".

## Solving vs verifying in the code
Knapsack decision: is there a subset with weight ≤ 5 and value ≥ 6? Items `A(2,3) B(3,4) C(4,5)`.

- `verify`: takes a certificate, sums and compares, **O(n)**. It rejects malformed certificates (index out of range or repeated).
- `solveByBruteForce`: tries all `2ⁿ` subsets; each bit of `mask` says whether the item is included.

`{A,B}` = weight 5, value 7 ✓ · `{B,C}` = weight 7 ✗

**Important:** rejecting one certificate does **not** mean the answer is no.

## Hamiltonian cycle
A cycle that visits every vertex exactly once and returns to the start.
- `verifyCycle`: each vertex once, and every consecutive pair (including last to first) is an edge. Polynomial.
- `findCycle`: tries `(n−1)!` orderings.

## P vs NP
- **P ⊆ NP** is proven: if you can solve quickly you can verify quickly (just run the algorithm).
- **Is P = NP?** Still open.

## Test yourself
How do you turn "minimum number of exam rooms" into a decision problem?

<details><summary>Answer</summary>

Can all exams be scheduled using at most K rooms?
</details>
