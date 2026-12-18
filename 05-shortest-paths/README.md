# 05 — Shortest Paths: Dijkstra, Min-Heap, Bellman–Ford

الملفات: [`dijkstra_array.cpp`](dijkstra_array.cpp) · [`min_heap.cpp`](min_heap.cpp) · [`dijkstra_priority_queue.cpp`](dijkstra_priority_queue.cpp) · [`bellman_ford.cpp`](bellman_ford.cpp)

## المسألة
أقل **مجموع أوزان** من source `s` لكل vertex. (BFS بيقلل عدد الـ edges مش الأوزان.)

- `dist[v]`: أحسن تكلفة لقيناها لحد دلوقتي (البداية ∞، والـ source = 0).
- `parent[v]`: اللي قبله في المسار.

## Relaxation
```cpp
if (dist[u] + w < dist[v]) { dist[v] = dist[u] + w; parent[v] = u; }
```
التحديث بيحصل **بس لو فيه تحسن حقيقي**، و `dist` و `parent` بيتغيروا مع بعض.

## Dijkstra بالـ array
كل round: اختار أقرب vertex لسه متزارش، ثبّته، واعمل relax لجيرانه.

- `w > INF - dist[u]` حماية من الـ overflow.
- `u == -1 || dist[u] == INF` ⇒ الباقي unreachable.
- `pathTo`: امشي ورا `parent` من الهدف للـ source واعكس.

### Trace
`A→B 7, A→C 2, C→B 3, C→D 8, C→E 10, B→D 2, D→E 4, D→F 6, E→G 3, F→G 2`

| Iteration | المختار | A | B | C | D | E | F | G |
|---|---|---|---|---|---|---|---|---|
| 1 | A | 0 | 7 | 2 | ∞ | ∞ | ∞ | ∞ |
| 2 | C | 0 | 5 | 2 | 10 | 12 | ∞ | ∞ |
| 3 | B | 0 | 5 | 2 | 7 | 12 | ∞ | ∞ |
| 4 | D | 0 | 5 | 2 | 7 | 11 | 13 | ∞ |
| 5 | E | 0 | 5 | 2 | 7 | 11 | 13 | 14 |
| 6 | F | 0 | 5 | 2 | 7 | 11 | 13 | 14 |
| 7 | G | 0 | 5 | 2 | 7 | 11 | 13 | 14 |

المسار لـ G: `A→C→B→D→E→G` = 14.

## ليه الاختيار الـ greedy آمن؟
لما نختار `u` صاحب أقل `dist`: أي مسار تاني ليه لازم يعدي على vertex لسه متثبتش، ودي تكلفته أصلاً ≥ `dist[u]`، والأوزان **≥ 0** فالتكملة مش هتقللها.

## Binary Min-Heap
- **Shape**: complete binary tree. **Order**: الأب ≤ ولاده. الجذر = الأصغر. (مش مترتبة بالكامل.)
- في array: `parent=(i−1)/2`, `left=2i+1`, `right=2i+2`.
- **Insert**: ضيف في الآخر، واطلع (sift up) طول ما أنت أصغر من أبوك.
- **Extract-min**: خد الجذر، هات آخر ورقة مكانه، وانزل (sift down) بالتبديل مع **أصغر** ابن.
- الاتنين **O(log n)**.

مثال: إضافة 2 على `[3,6,4,9,8,7,5]` → `[2,3,4,6,8,7,5,9]`.

### STL
`priority_queue` افتراضياً max-heap؛ `greater<>` بتخليها min-heap. بنخزن `(distance, vertex)` والمسافة **الأول**. و `pop()` مبترجعش حاجة، فاقرا `top()` قبلها.

## Dijkstra بالـ priority queue
- مفيش decrease-key، فكل تحسن بيعمل **push جديد**.
- `if (d != dist[u]) continue;` بيتجاهل النسخ القديمة (**stale entries**).
- مثال: `(7,B)` بتتساب لأن `dist[B]` بقت 5.

## التعقيد

| | Array | Lazy heap |
|---|---|---|
| Time | O(V²) | O((V+E) log V) |
| Space (فوق الجراف) | O(V) | O(V+E) |
| الأنسب | dense graph | sparse graph |

مثال: `V=1000, E≈500,000` → array. و `V=100,000, E=300,000` → heap.

## الأوزان السالبة
`S→A 3, S→B 4, B→A −2, A→C 1`

Dijkstra بيثبت `A=3` بدري فيطلع `C=4`، والصح `A=2, C=3`.

## Bellman–Ford
- مفيش تثبيت: **V−1** مرور على **كل** الـ edges.
- ليه V−1؟ أقصر مسار بسيط فيه بالكتير `V−1` edges، وكل مرور بيضمن edge زيادة.
- مرور إضافي: لو لسه فيه تحسن ⇒ **negative cycle**.
- Time **O(VE)**.

> المحاضرة بتشرح فكرة Bellman–Ford وبتقول إن التنفيذ الكامل في المحاضرة اللي بعدها، ومش موجودة في الملفات. فالكود هنا إضافة على أساس الفكرة دي.

| | Dijkstra | Bellman–Ford |
|---|---|---|
| أوزان سالبة | لا | أيوه |
| بيكشف negative cycle | لا | أيوه |
| الوقت | O((V+E) log V) | O(VE) |

## اختبر نفسك
ليه تحويل العملات (أوزان `−log(rate)`) مينفعش مع Dijkstra؟

<details><summary>الإجابة</summary>

الأوزان ممكن تبقى سالبة. استخدم Bellman–Ford.
</details>
