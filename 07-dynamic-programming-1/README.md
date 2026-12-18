# 07: Dynamic Programming I

Files: [`fibonacci.cpp`](fibonacci.cpp) · [`climbing_stairs.cpp`](climbing_stairs.cpp)

## The idea
**Solve → Store → Reuse.** Solve each small problem once and save its answer.

| Property | Question |
|---|---|
| Overlapping subproblems | Do the same small problems recur? |
| Optimal substructure | Is the best answer built from best answers to smaller problems? |

Binary search and merge sort are recursive but need **no** DP, because their subproblems never repeat. Fibonacci has overlapping subproblems but is **not** an optimization problem.

## Fibonacci four ways

| Function | Approach | Time | Space |
|---|---|---|---|
| `fibRecursive` | plain recursion | O(2ⁿ) (upper bound) | O(n) stack |
| `fibMemo` | top-down + cache | O(n) | O(n) |
| `fibTable` | bottom-up | O(n) | O(n) |
| `fibOptimized` | two variables | O(n) | O(1) |

- **Plain `fib(5)`**: 15 calls for only 6 distinct subproblems. Calls for `fib(0..5)` are `3, 5, 3, 2, 1, 1`.
- **Memoization**: `-1` means not computed yet. A **cache hit** returns immediately, a **miss** computes and stores. Base cases return directly, so their memo slots stay `-1`.
- **Tabulation**: `dp[0]=0, dp[1]=1`, then fill from 2. The `if (n<=1)` guard avoids writing outside the array when `n = 0`.
- **Space optimized**: each value needs only the previous two.

The code uses `long long` instead of `int` to handle larger values (up to `fib(92)`).

## Climbing stairs
Climb `n` steps taking 1 or 2 at a time. How many ways? (Order matters.)

1. **State**: `ways[i]` = number of ways to reach step `i`.
2. **Recurrence**: the last move was 1 or 2, so `ways[i] = ways[i−1] + ways[i−2]`.
3. **Base**: `ways[0] = 1` (the empty sequence), `ways[1] = 1`.

| i | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|---|
| ways | 1 | 1 | 2 | 3 | 5 | 8 | 13 |

If 1, 2 or 3 steps are allowed (`waysThreeSteps`): `ways[i] = ways[i−1] + ways[i−2] + ways[i−3]`.

## Steps for solving any DP problem
1. Define the state
2. Derive the recurrence
3. Identify base cases
4. Choose memoization or tabulation
5. Set the evaluation order
6. Analyze complexity

## Test yourself
A loop fills `dp[i] = dp[i-1] + dp[i-2]` from 2 to n. Top-down or bottom-up?

<details><summary>Answer</summary>

Bottom-up: it fills the table from the base cases without recursion.
</details>
