# 07 — Dynamic Programming I

الملفات: [`fibonacci.cpp`](fibonacci.cpp) · [`climbing_stairs.cpp`](climbing_stairs.cpp)

## الفكرة
**Solve → Store → Reuse.** حل المسألة الصغيرة مرة واحدة واحفظ ناتجها.

| الخاصية | السؤال |
|---|---|
| Overlapping subproblems | نفس المسألة الصغيرة بتتكرر؟ |
| Optimal substructure | أحسن حل بيتبني من أحسن حلول أصغر؟ |

Binary search و merge sort recursive بس **مش** محتاجين DP لأن مسائلهم مبتتكررش.
Fibonacci فيها overlapping لكنها **مش** مسألة optimization.

## Fibonacci بأربع طرق

| الدالة | الأسلوب | Time | Space |
|---|---|---|---|
| `fibRecursive` | recursion عادي | O(2ⁿ) (upper bound) | O(n) stack |
| `fibMemo` | top-down + cache | O(n) | O(n) |
| `fibTable` | bottom-up | O(n) | O(n) |
| `fibOptimized` | متغيرين بس | O(n) | O(1) |

- **`fib(5)` العادية**: 15 call على 6 مسائل مختلفة بس. عدد مرات `fib(0..5)` = `3, 5, 3, 2, 1, 1`.
- **Memoization**: `-1` معناها لسه متحسبش. **cache hit** → ارجع فوراً، **miss** → احسب وخزن. الـ base cases بترجع مباشرة فمكانهم في الـ memo بيفضل `-1`.
- **Tabulation**: `dp[0]=0, dp[1]=1` وبعدين من 2. الـ `if (n<=1)` بتمنع الكتابة برة المصفوفة لما `n = 0`.
- **Space optimized**: كل قيمة محتاجة آخر اتنين بس.

الكود بيستخدم `long long` بدل `int` عشان يستحمل أرقام أكبر (لحد `fib(92)`).

## Climbing Stairs
بتطلع `n` سلمة، وكل خطوة 1 أو 2. كام طريقة؟ (الترتيب مهم.)

1. **State**: `ways[i]` = عدد الطرق للوصول للسلمة `i`.
2. **Recurrence**: آخر خطوة يا 1 يا 2 → `ways[i] = ways[i−1] + ways[i−2]`.
3. **Base**: `ways[0] = 1` (طريقة فاضية)، `ways[1] = 1`.

| i | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|---|
| ways | 1 | 1 | 2 | 3 | 5 | 8 | 13 |

لو مسموح 1 أو 2 أو 3 (`waysThreeSteps`): `ways[i] = ways[i−1] + ways[i−2] + ways[i−3]`.

## خطوات حل أي DP
1. Define the state
2. Derive the recurrence
3. Identify base cases
4. Memoization ولا tabulation
5. Set the order
6. Analyze complexity

## اختبر نفسك
لوب بيملا `dp[i] = dp[i-1] + dp[i-2]` من 2 لـ n: top-down ولا bottom-up؟

<details><summary>الإجابة</summary>

Bottom-up: بيملا من الـ base cases من غير recursion.
</details>
