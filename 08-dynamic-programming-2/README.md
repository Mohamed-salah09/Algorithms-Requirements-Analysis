# 08 — Dynamic Programming II: Knapsack & LCS

الملفات: [`fractional_knapsack.cpp`](fractional_knapsack.cpp) · [`knapsack_01.cpp`](knapsack_01.cpp) · [`longest_common_subsequence.cpp`](longest_common_subsequence.cpp)

## Fractional Knapsack (Greedy)
العناصر **تتقسم**. رتب بـ `value/weight` وخد الأعلى، ولو مش داخل كله خد جزء.

Capacity 50: `A(10,60)` r=6 · `B(20,100)` r=5 · `C(30,120)` r=4
→ A + B + ⅔C = **240**.

**ليه صح؟ (exchange argument):** استبدال وحدة وزن نسبتها 4 بوحدة نسبتها 6 بيزود القيمة 2 بنفس الوزن. **O(n log n)**.

## 0/1 Knapsack (DP)
العنصر يا كله يا بلاش. على نفس المثال greedy يدي 160 والأمثل `B+C = 220`.

**State:** `dp[i][w]` = أكبر قيمة بأول `i` عناصر وسعة `w`.

```
لو weight[i] > w:  dp[i][w] = dp[i-1][w]
غير كده:           dp[i][w] = max(dp[i-1][w], value[i] + dp[i-1][w - weight[i]])
```
الاتنين من الصف `i−1` عشان العنصر ميتاخدش مرتين.

### الجدول: capacity 5، `A(2,3) B(3,4) C(4,5)` (وزن، قيمة)

| | 0 | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|---|
| — | 0 | 0 | 0 | 0 | 0 | 0 |
| A | 0 | 0 | 3 | 3 | 3 | 3 |
| A,B | 0 | 0 | 3 | 4 | 4 | 7 |
| A,B,C | 0 | 0 | 3 | 4 | 5 | **7** |

### Backtracking (`chosenItems`)
ابدأ من `dp[3][5]`. لو القيمة **زي اللي فوقها** العنصر متاخدش، غير كده اتاخد واطرح وزنه.
`C` ✗ → `B` ✓ (w=2) → `A` ✓ (w=0). النتيجة **{A, B}**.

| الطريقة | Time | Space |
|---|---|---|
| `rec` | O(2ⁿ) | O(n) |
| `solve` (memo) | O(nW) | O(nW) |
| `buildTable` | O(nW) | O(nW) |

## Longest Common Subsequence
- **Substring**: حروف متتالية. **Subsequence**: نفس الترتيب بس ممكن تنط. (`ACE` subsequence من `ABCDE`.)

**State:** `dp[i][j]` = طول الـ LCS لأول `i` حرف من X وأول `j` من Y.

```
لو X[i] == Y[j]:  dp[i][j] = 1 + dp[i-1][j-1]          // قطري
غير كده:          dp[i][j] = max(dp[i-1][j], dp[i][j-1])  // فوق أو شمال
```

### الجدول: `X = ABCD`, `Y = ACBD`

| | ∅ | A | C | B | D |
|---|---|---|---|---|---|
| ∅ | 0 | 0 | 0 | 0 | 0 |
| A | 0 | 1 | 1 | 1 | 1 |
| B | 0 | 1 | 1 | 2 | 2 |
| C | 0 | 1 | 2 | 2 | 2 |
| D | 0 | 1 | 2 | 2 | **3** |

### Backtracking (`reconstruct`)
match → سجل الحرف واطلع قطري. غير كده روح للأكبر، ولو **tie** الكود بيروح شمال. بنجمع `D, C, A` ونعكس → **`ACD`**. (`ABD` كمان صح.)

Time/Space **O(mn)**، والـ backtracking **O(m+n)**. لو محتاج الطول بس، كفاية صفين.

## Greedy ولا DP؟

| | Greedy | DP |
|---|---|---|
| القرار | اختيار واحد ومفيش رجوع | قارن كل البدائل |
| مثال | Fractional knapsack | 0/1 knapsack |

## وصفة DP
افهم القيود ← حدد القرارات ← State ← Recurrence ← Base cases ← ترتيب الملء ← املا ← خد الناتج ← Reconstruct ← حلل التعقيد.
