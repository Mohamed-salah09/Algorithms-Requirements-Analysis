# 02: Divide & Conquer

Files: [`binary_search.cpp`](binary_search.cpp) · [`merge_sort.cpp`](merge_sort.cpp) · [`maximum_subarray.cpp`](maximum_subarray.cpp) · [`count_inversions.cpp`](count_inversions.cpp)

## The idea
1. **Divide**: split the problem into smaller problems of the same type.
2. **Conquer**: solve each recursively (or directly at the base case).
3. **Combine**: assemble the answers.

It works when the subproblems are **independent** and the combine step is **cheap**. If subproblems repeat, use Dynamic Programming instead.

## Recurrences: the four steps
`T(n) = a·T(n/b) + f(n)`
1. `a` = number of recursive calls.
2. `b` = the factor the size shrinks by.
3. `f(n)` = work done outside the calls.
4. Write the equation.

## Recursion tree for `T(n) = 2T(n/2) + n`

| Level | Nodes | Problem size | Level total |
|---|---|---|---|
| 0 | 1 | n | n |
| 1 | 2 | n/2 | n |
| 2 | 4 | n/4 | n |
| … | … | … | n |
| log₂n | n | 1 | n |

There are `log₂n + 1` levels, so **Θ(n log n)**.

## Master Theorem
Compare `f(n)` with `n^(log_b a)` (the cost of the leaves):

| Case | Condition | Result |
|---|---|---|
| 1 (leaves dominate) | `f(n) = O(n^(log_b a − ε))` | `Θ(n^(log_b a))` |
| 2 (balanced) | `f(n) = Θ(n^(log_b a))` | `Θ(n^(log_b a) · log n)` |
| 3 (root dominates) | `f(n) = Ω(n^(log_b a + ε))` and `a·f(n/b) ≤ c·f(n)` with `c<1` | `Θ(f(n))` |

| Recurrence | Case | Result |
|---|---|---|
| `T(n/2) + 1` | 2 | Θ(log n) |
| `2T(n/2) + n` | 2 | Θ(n log n) |
| `4T(n/2) + n` | 1 | Θ(n²) |
| `2T(n/2) + n²` | 3 | Θ(n²) |
| `3T(n/9) + 1` | 1 | Θ(√n) |
| `8T(n/2) + n²` | 1 | Θ(n³) |

**It does not apply** when subproblems have unequal sizes (`T(n/3)+T(2n/3)+n`), when `f(n)` falls in the gap between cases (`2T(n/2) + n log n` gives Θ(n log² n)), or when `a`/`b` are not constants.

## Binary search
- **The array must be sorted.**
- `if (lo > hi) return -1;` is the base case: no elements left.
- `mid = lo + (hi - lo) / 2` instead of `(lo+hi)/2` to avoid overflow.
- If `a[mid] < x`, then `x` can only be on the right, so half the array is discarded.
- **Proof by induction:** size 0 is correct (not found). Each call is on a smaller size, which is correct by hypothesis, and the size shrinks so it terminates.

Trace on `[2,5,8,12,16,23,38,56]` with target 23: `mid=3 → 12 < 23` go right, `mid=5 → 23` found. Only two comparisons.

## Merge sort
- Split in two, sort each half, then `mergeHalves`: two pointers `i` and `j`, always taking the smaller.
- `a[i] <= a[j]` makes it **stable**.
- **Θ(n log n)** in every case, O(n) space.

## Maximum subarray
The largest sum of a **contiguous** run. The best run lies in the left half, the right half, or **crosses the middle**.
- `maxCrossing`: scan left from `mid` recording the best sum, scan right from `mid+1` likewise, and add them.
- `[-2,1,-3,4,-1,2,1]`: left = 4, right = 3, crossing = **6** (`[4,-1,2,1]`).
- `T(n) = 2T(n/2) + O(n)`, so **Θ(n log n)** (compared with O(n³) naive and O(n²) with prefix sums).

## Counting inversions
An inversion is a pair `i < j` with `A[i] > A[j]`. It measures how unsorted an array is: 0 when sorted, `n(n−1)/2` when reversed.

**The trick in the merge:** both halves are sorted, so if `a[j]` from the right is taken before `a[i]` from the left, **every** element still left in the left half is bigger than it: `count += mid - i + 1`.

`L=[2,4]`, `R=[1,3]`: take 1 (+2), take 2, take 3 (+1), take 4. Total **3**.

## Note
The lecture mentions Strassen and FFT as examples of D&C without covering them, so they are not included here.

## Test yourself
Write and solve the recurrence: 3 calls each on `n/3`, with `O(n²)` extra work.

<details><summary>Answer</summary>

`T(n) = 3T(n/3) + n²`, Case 3, so Θ(n²).
</details>
