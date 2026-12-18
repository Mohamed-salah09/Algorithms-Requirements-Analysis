# 01: Correctness & Complexity

Files: [`duplicate_detection.cpp`](duplicate_detection.cpp) · [`correctness_examples.cpp`](correctness_examples.cpp)

## 1. Specify the problem before writing code

| Part | Question | In the duplicate student ID example |
|---|---|---|
| Input | Shape and size? | Array `A` of `n` integers |
| Output | Exactly what is required? | TRUE if there are `i ≠ j` with `A[i] = A[j]` |
| Constraints | Limits? | `1 ≤ n ≤ 10⁶`, values in `[1, 10⁶]` |
| Assumptions | What do we assume? | The array fits in memory and nobody modifies it |

**The constraints choose the algorithm.**

## 2. Four solutions to one problem

### Brute force: `bruteForce`
- The outer loop runs over `i`, the inner over `j = i+1`, so no element is compared with itself and no pair is repeated.
- `n(n−1)/2` comparisons, so **Θ(n²)** time and **O(1)** space.
- Its correctness is obvious, so it is the reference for checking faster solutions.

### Sort + scan: `sortAndScan`
- After sorting, duplicates must be adjacent, so comparing `a[i-1]` with `a[i]` is enough.
- **Θ(n log n)**, dominated by the sort.
- The vector is taken **by value** so the caller's data is untouched, which costs O(n) space. If modifying the input is allowed, the extra space is small.

### Hash set: `hashSet`
- `seen.insert(x).second` is `false` if `x` was already present.
- **O(n) expected**, **O(n²) worst case** (all keys collide), **O(n)** space.

### Bit vector: `bitVector`
- One bit per possible value: 10⁶ bits ≈ **125 KB**.
- Requires bounded values `[1, M]`. Time O(n + M).

## 3. Asymptotic notation

| Symbol | Meaning | Definition |
|---|---|---|
| **O** | Upper bound | `∃ c>0, n₀ : f(n) ≤ c·g(n)` for all `n ≥ n₀` |
| **Ω** | Lower bound | `f(n) ≥ c·g(n)` |
| **Θ** | Tight bound | Both O and Ω |

Example: `3n² + 5n + 7 = Θ(n²)`.

**Linear search:** best Θ(1), worst Θ(n), average Θ(n) (assuming the target is present and equally likely anywhere; expected comparisons `(n+1)/2`).

**Five mistakes that cost marks:** confusing O with Θ; not stating which case; confusing the problem with the algorithm; ignoring space; treating O(n log n) as O(n).

**Rule of thumb:** assume about 10⁸ operations per second. `O(n²)` with `n = 10⁶` is 10¹² operations, about 2.8 hours.

## 4. Proving correctness

**Correct = partial correctness (if it halts, the output is right) + termination (it must halt).** Passing tests is **not** a proof.

### Loop invariant: a property true at the start of every iteration
1. **Initialization**: true before the first iteration.
2. **Maintenance**: if true at one iteration, still true at the next.
3. **Termination**: when the loop ends, the invariant plus the exit condition gives the goal.

| Function | Invariant | At exit |
|---|---|---|
| `linearSearch` | `t ∉ A[0..i−1]` | Either found at `i`, or `i = n` so it is absent |
| `insertionSort` | `A[0..i−1]` holds the first i elements, sorted | `i = n`, so everything is sorted |
| `maximum` | `best` is the largest of `A[0..i−1]` | `best` is the largest overall |

**How `insertionSort` works:** take `key = a[i]`, shift every larger element one step right, and drop `key` into the gap. Best case Θ(n) (already sorted), worst Θ(n²).

### Induction (for recursive algorithms)
Base case, then assume it holds for all smaller sizes, then prove size `n`. (Example: binary search in folder 02.)

### Counterexample
One wrong input is enough to refute an algorithm:
- `flawedDuplicateCheck`: `[1,2,2,3,4]` has a duplicate but the check says no.
- **Second largest** in `[5,5,3]`: if it means the second *distinct* value the answer is 3; if duplicates count it is 5. **Clarify the specification first.**

## 5. The design cycle
`Problem → Constraints → Candidate → Correctness → Efficiency → Refinement`

## Test yourself
1. `n = 2×10⁶`, values up to 10⁹, 32 MB memory: which algorithm?
2. What is wrong with "hash set is O(n) time and O(1) space"?

<details><summary>Answers</summary>

1. Sort + scan (a hash set would exceed 32 MB).
2. Space is O(n), and O(n) time is only the expected case, not the worst case.
</details>
