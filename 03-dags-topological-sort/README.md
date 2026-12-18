# 03 — DAGs & Topological Sorting

الملفات: [`topological_sort_kahn.cpp`](topological_sort_kahn.cpp) · [`topological_sort_dfs.cpp`](topological_sort_dfs.cpp) · [`validate_ordering.cpp`](validate_ordering.cpp)

## المفاهيم
- السهم `u → v` معناه "`u` لازم يخلص قبل `v`".
- **DAG** = Directed Acyclic Graph: جراف موجه من غير أي cycle.
- **Topological order**: ترتيب للـ vertices بحيث لكل edge `u → v` يكون `u` قبل `v`.
- الترتيب موجود **لو وبس لو** الجراف DAG. وممكن يكون فيه أكتر من ترتيب صح.

الجراف متخزن **adjacency list**: `g[u]` = كل `v` فيه edge من `u` ليه.

## التأكد من ترتيب — `isValidOrder`
سجل مكان كل vertex في `pos`، وبعدين لكل edge اتأكد إن `pos[u] < pos[v]`. edge واحد مكسور = ترتيب غلط.

## Kahn's Algorithm (من الأول للآخر)
1. احسب الـ **in-degree** (عدد الأسهم الداخلة) لكل vertex.
2. حط في الـ queue كل اللي in-degree بتاعه 0.
3. طلّع `u`، ضيفه للترتيب، وقلل in-degree كل جار. اللي يوصل 0 يدخل الـ queue.
4. لو `order.size() < V` ⇒ **فيه cycle**.

### Trace: الجراف K (`5→0, 5→2, 4→0, 4→1, 2→3, 3→1`)

| بعد معالجة | Queue | Ordering |
|---|---|---|
| البداية | 4, 5 | — |
| 4 | 5 | 4 |
| 5 | 0, 2 | 4 5 |
| 0 | 2 | 4 5 0 |
| 2 | 3 | 4 5 0 2 |
| 3 | 1 | 4 5 0 2 3 |
| 1 | — | 4 5 0 2 3 1 |

### FIFO ولا أصغر label؟
فيه نسختين في الكود:
- `kahn`: queue عادية، **O(V+E)**.
- `kahnSmallestFirst`: min-heap، بيختار دايماً أصغر vertex متاح، **O((V+E) log V)**.

الفرق بيظهر في الترتيب: على الجراف D النسخة التانية بتطلع `A B C D F E` زي السلايدز. لو في الامتحان قالك "smallest available label first" استخدم القاعدة دي.

## DFS-based (من الآخر للأول)
3 حالات لكل vertex:

| الحالة | المعنى |
|---|---|
| `UNVISITED` | لسه |
| `VISITING` | على مسار الـ recursion الحالي |
| `FINISHED` | كل جيرانه خلصوا |

- edge رايح لـ `VISITING` = **back edge** = cycle.
- edge رايح لـ `FINISHED` عادي.
- بنضيف الـ vertex لـ `finish` **لما يخلص** مش لما نكتشفه، وفي الآخر **نعكس**.
- اللوب الخارجي في `topologicalSort` عشان الأجزاء المنفصلة.

**ليه العكس صح؟** لأي `u → v` في DAG، `v` بيخلص قبل `u`. فبعد العكس `u` ييجي الأول.

### Trace: الجراف D (`A→B, A→C, B→D, C→D, D→E, F→E`)
Finishing: `E D B C A F` → العكس: **`F A C B D E`**

## مقارنة

| | Kahn | DFS |
|---|---|---|
| الفكرة | شيل اللي in-degree = 0 | اعكس ترتيب الانتهاء |
| Data structures | queue + in-degree | recursion + state |
| كشف الـ cycle | عدد المعالج < V | edge لـ VISITING |
| Time / Aux space | O(V+E) / O(V) | O(V+E) / O(V) |

## اختبر نفسك
لو Kahn وقف ولسه فيه vertices، هل كلهم على cycle؟

<details><summary>الإجابة</summary>

لا. ممكن يكون منهم descendants لـ cycle مستنيينها.
</details>
