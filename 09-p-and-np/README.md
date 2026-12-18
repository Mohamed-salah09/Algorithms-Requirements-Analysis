# 09 — Understanding P and NP

الملفات: [`knapsack_verify_vs_solve.cpp`](knapsack_verify_vs_solve.cpp) · [`hamiltonian_cycle.cpp`](hamiltonian_cycle.cpp)

## أساسيات
- **Problem** = المطلوب إيه. **Algorithm** = بنجيبه إزاي.
- **Polynomial** `O(nᵏ)`: عملي نظرياً. **Exponential** `O(2ⁿ)`: كل عنصر زيادة بيضاعف الشغل.
- `n¹⁰⁰` لسه polynomial. في `2ⁿ` الـ `n` في الأس.

| n | n³ | 2ⁿ |
|---|---|---|
| 10 | 1,000 | 1,024 |
| 30 | 27,000 | ~10⁹ |
| 50 | 125,000 | ~10¹⁵ |

## Optimization vs Decision
- **Optimization**: هات أحسن حل.
- **Decision**: نعم / لا.
- التحويل: ضيف threshold `K`. ("أقل مسافة؟" → "فيه مسار تكلفته ≤ 10؟")

**P و NP متعرفين على decision problems بس.**

## P
مسائل بتتحل في وقت polynomial بخوارزمية deterministic. أمثلة: البحث في list، وجود مسار (BFS/DFS)، مسار تكلفته ≤ K بأوزان موجبة (Dijkstra)، وجود cycle.

## NP
كل إجابة **Yes** ليها **certificate** حجمه polynomial وبيتـ**verify** في وقت polynomial.

> NP = **Nondeterministic Polynomial**، مش "Not Polynomial".

## Solving vs Verifying في الكود
Knapsack decision: فيه subset وزنها ≤ 5 وقيمتها ≥ 6؟ العناصر `A(2,3) B(3,4) C(4,5)`.

- `verify`: بتاخد certificate وتجمع وتقارن → **O(n)**. وبترفض الـ certificate الغلط (index برة أو متكرر).
- `solveByBruteForce`: بتجرب كل `2ⁿ` subsets. الـ `mask` كل bit فيه يعني العنصر داخل ولا لأ.

`{A,B}` = وزن 5 قيمة 7 ✓ · `{B,C}` = وزن 7 ✗

**مهم:** رفض certificate واحد **مش** معناه إن الإجابة No.

## Hamiltonian Cycle
cycle بتزور كل vertex مرة واحدة وترجع للبداية.
- `verifyCycle`: كل vertex مرة، وكل متتاليين بينهم edge (والأخير مع الأول) → polynomial.
- `findCycle`: بتجرب `(n−1)!` ترتيب.

## P vs NP
- **P ⊆ NP** مثبتة: لو تقدر تحل بسرعة تقدر تتأكد بسرعة (شغّل الخوارزمية نفسها).
- **هل P = NP؟** لسه مفتوحة.

## اختبر نفسك
"أقل عدد قاعات للامتحانات" إزاي تبقى decision problem؟

<details><summary>الإجابة</summary>

هل ممكن نجدول كل الامتحانات في K قاعة بالكتير؟
</details>
