# 06 — Greedy & Minimum Spanning Trees

الملفات: [`coin_change.cpp`](coin_change.cpp) · [`activity_selection.cpp`](activity_selection.cpp) · [`kruskal.cpp`](kruskal.cpp) · [`prim.cpp`](prim.cpp)

## Greedy
خد أحسن اختيار **دلوقتي** ومترجعش فيه. صح بس لو المسألة فيها:
1. **Greedy-choice property**: فيه حل أمثل بيحتوي الاختيار ده.
2. **Optimal substructure**: اللي فاضل نفس المسألة بحجم أصغر.

### مثال بيفشل فيه
عملات `{1,3,4}` والمبلغ 6: greedy يدي `4+1+1` (3 عملات)، والأمثل `3+3`. دالة `optimalCoins` بتحلها بالـ DP (إضافة للمقارنة).

## Activity Selection
أكبر عدد أنشطة من غير تداخل في أوضة واحدة.
1. رتّب بـ **finish time**.
2. خد الأول.
3. خد أي نشاط `start >= lastFinish`.

اللي يخلص بدري بيسيب أكبر وقت للباقي. **O(n log n)**.

`A1(1,4)` ✓ · A2, A3 ✗ · `A4(5,7)` ✓ · A5–A7 ✗ · `A8(8,11)` ✓ → **{A1, A4, A8}**

## Minimum Spanning Tree
- **Spanning tree**: بتوصل كل الـ vertices من غير cycles، بـ `V−1` edges.
- **MST**: أقل مجموع أوزان. (جراف undirected, connected, weighted.)
- **Cut property**: أرخص edge بيعبر أي تقسيمة للجراف آمن إنه يدخل الـ MST.
- لو كل الأوزان مختلفة، الـ MST **وحيدة**.
- **MST ≠ shortest path tree**: المسار `A–B–C` في الـ MST طوله 7، والـ edge المباشر `AC` طوله 5.

## جراف المحاضرة
`FG=1, EF=2, BC=3, AB=4, AC=5, BD=8, CD=9, CE=10, DE=11, DF=12`

## Kruskal
رتّب الـ edges، وخد الأرخص طالما **مش بيعمل cycle**.

**DSU:**
- `find(x)`: ممثل المجموعة، مع **path compression**.
- `unite(a,b)`: يدمج (**union by size**)، ويرجع `false` لو نفس المجموعة (يعني cycle).

| Edge | القرار | المجموع |
|---|---|---|
| FG, EF, BC, AB | ✓ | 1, 3, 6, 10 |
| AC | ✗ cycle | 10 |
| BD | ✓ | 18 |
| CD | ✗ cycle | 18 |
| CE | ✓ (6 edges، خلصنا) | **28** |

**O(E log E)** (الترتيب هو المسيطر).

## Prim
كبّر **شجرة واحدة** من vertex بداية: كل مرة أرخص edge من جوة الشجرة لبرة.
- الـ queue فيها `(weight, from, to)`.
- `if (inTree[v]) continue;` الطرفين جوة ⇒ تجاهل.

من A: `AB(4) → BC(3) → BD(8) → CE(10) → EF(2) → FG(1)` = **28**

## مقارنة

| | Kruskal | Prim |
|---|---|---|
| الاختيار | أرخص edge آمن في أي حتة | أرخص edge خارج من الشجرة |
| البداية | ترتيب كل الـ edges | vertex مختار |
| Data structure | DSU | priority queue |
| النمو | أجزاء كتير بتتدمج | شجرة واحدة |
| Time | O(E log E) | O(V²) بـ matrix أو O(E log V) بـ heap |

## تطبيقات
شبكة fiber بين مباني الجامعة، شبكات sensors، مواسير مياه.

## اختبر نفسك
أنهي خوارزمية لكل مهمة: أكتر عدد اجتماعات / توصيل المكاتب بأقل كابل / أسرع طريق بين مكتبين؟

<details><summary>الإجابة</summary>

Activity selection / Kruskal أو Prim / Dijkstra.
</details>
