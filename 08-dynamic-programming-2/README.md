# 08: Dynamic Programming II (Knapsack & LCS)

Files: [`fractional_knapsack.cpp`](fractional_knapsack.cpp) · [`knapsack_01.cpp`](knapsack_01.cpp) · [`longest_common_subsequence.cpp`](longest_common_subsequence.cpp)

## Fractional knapsack (greedy)
Items **can be split**. Sort by `value/weight`, take the highest ratio first, and take a fraction of the last item if it does not fit whole.

Capacity 50: `A(10,60)` ratio 6 · `B(20,100)` ratio 5 · `C(30,120)` ratio 4
gives A + B + ⅔C = **240**.

**Why it is correct (exchange argument):** swapping one unit of weight with ratio 4 for one with ratio 6 raises the value by 2 at the same weight. **O(n log n)**.

## 0/1 knapsack (DP)
Each item is taken whole or not at all. On the same data greedy gives 160, while the optimum is `B+C = 220`.

**State:** `dp[i][w]` = best value using the first `i` items with capacity `w`.

```
if weight[i] > w:  dp[i][w] = dp[i-1][w]
otherwise:         dp[i][w] = max(dp[i-1][w], value[i] + dp[i-1][w - weight[i]])
```
Both options read row `i−1`, so an item cannot be used twice.

### Table: capacity 5, `A(2,3) B(3,4) C(4,5)` (weight, value)

| | 0 | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|---|
| none | 0 | 0 | 0 | 0 | 0 | 0 |
| A | 0 | 0 | 3 | 3 | 3 | 3 |
| A,B | 0 | 0 | 3 | 4 | 4 | 7 |
| A,B,C | 0 | 0 | 3 | 4 | 5 | **7** |

### Backtracking (`chosenItems`)
Start at `dp[3][5]`. If the value **equals the cell above**, the item was not taken; otherwise it was, and its weight is subtracted.
`C` ✗ → `B` ✓ (w=2) → `A` ✓ (w=0). Result **{A, B}**.

| Method | Time | Space |
|---|---|---|
| `rec` | O(2ⁿ) | O(n) |
| `solve` (memo) | O(nW) | O(nW) |
| `buildTable` | O(nW) | O(nW) |

## Longest common subsequence
- **Substring**: consecutive characters. **Subsequence**: same order but characters may be skipped. (`ACE` is a subsequence of `ABCDE`.)

**State:** `dp[i][j]` = LCS length of the first `i` characters of X and the first `j` of Y.

```
if X[i] == Y[j]:  dp[i][j] = 1 + dp[i-1][j-1]             // diagonal
otherwise:        dp[i][j] = max(dp[i-1][j], dp[i][j-1])  // up or left
```

### Table: `X = ABCD`, `Y = ACBD`

| | ∅ | A | C | B | D |
|---|---|---|---|---|---|
| ∅ | 0 | 0 | 0 | 0 | 0 |
| A | 0 | 1 | 1 | 1 | 1 |
| B | 0 | 1 | 1 | 2 | 2 |
| C | 0 | 1 | 2 | 2 | 2 |
| D | 0 | 1 | 2 | 2 | **3** |

### Backtracking (`reconstruct`)
On a match, record the character and move diagonally. Otherwise move toward the larger neighbour; on a **tie** the code moves left. It collects `D, C, A` and reverses to **`ACD`**. (`ABD` is also valid.)

Time/space **O(mn)**, backtracking **O(m+n)**. If only the length is needed, two rows are enough.

## Greedy or DP?

| | Greedy | DP |
|---|---|---|
| Decision | One choice, no going back | Compare all alternatives |
| Example | Fractional knapsack | 0/1 knapsack |

## The DP recipe
Understand the constraints, identify the decisions, define the state, derive the recurrence, set base cases, choose the evaluation order, fill the table, read the answer, reconstruct, analyze complexity.
