# Algorithms-Requirements-Analysis

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue)

**Design and Analysis of Algorithms**: C++ implementations of the course topics, each with detailed study notes.

## Contents

| # | Topic | Week | Code |
|---|---|---|---|
| [01](01-foundations) | Correctness & Complexity | 1 | Duplicate detection, loop invariants, counterexamples |
| [02](02-divide-and-conquer) | Divide & Conquer, Recurrences, Master Theorem | 2–4 | Binary search, merge sort, max subarray, inversions |
| [03](03-dags-topological-sort) | DAGs & Topological Sorting | 4–5 | Kahn, DFS, validation |
| [04](04-strongly-connected-components) | Strongly Connected Components | 6 | Kosaraju, condensation |
| [05](05-shortest-paths) | Shortest Paths | 7–8 | Dijkstra (array / heap), min-heap, Bellman–Ford |
| [06](06-greedy-and-mst) | Greedy & MST | 8–9 | Activity selection, Kruskal, Prim |
| [07](07-dynamic-programming-1) | Dynamic Programming I | 10 | Fibonacci, climbing stairs |
| [08](08-dynamic-programming-2) | Dynamic Programming II | 11 | Knapsack (fractional / 0-1), LCS |
| [09](09-p-and-np) | P & NP | 12 | Verify vs solve, Hamiltonian cycle |
| [10](10-reductions-np-completeness) | Reductions & NP-Completeness ⚠️ | 12–13 | Independent set → vertex cover |

⚠️ Folder 10 is based on the course outline only; it is not taken from lecture slides.

## Running

Requires `g++` with C++17 support (on Windows use Git Bash or WSL for the script).

```bash
./run_all.sh                         # every program
./run_all.sh 05-shortest-paths       # one topic
g++ -std=c++17 06-greedy-and-mst/kruskal.cpp -o kruskal && ./kruskal   # one file
```

Each program runs the lecture examples and checks the results with `assert`, so a broken change is caught immediately. Do not build with `-DNDEBUG`, which disables the asserts.

## Complexity summary

| Algorithm | Time | Extra space |
|---|---|---|
| Binary search (recursive) | O(log n) | O(log n) |
| Merge sort / inversions | O(n log n) | O(n) |
| Max subarray (D&C) | O(n log n) | O(log n) |
| Topological sort | O(V+E) | O(V) |
| Kosaraju | O(V+E) | O(V+E) |
| Dijkstra (array) | O(V²) | O(V) |
| Dijkstra (heap) | O((V+E) log V) | O(V+E) |
| Bellman–Ford | O(VE) | O(V) |
| Activity selection | O(n log n) | O(n) |
| Kruskal | O(E log E) | O(V+E) |
| Prim (lazy heap) | O(E log V) | O(V+E) |
| 0/1 Knapsack | O(nW) | O(nW) |
| LCS | O(mn) | O(mn) |

## How to study from this repo
1. Read the topic's `README.md`.
2. Work the trace on paper before looking at the table.
3. Read the code and run it.
4. Change the input and predict the output before running.
5. Answer the "Test yourself" question.
