# Algorithms-Requirements-Analysis

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue)

**Design and Analysis of Algorithms** — تنفيذ بلغة C++ لمواضيع المادة، مع شرح بالعربي لكل موضوع للمذاكرة.

## المحتويات

| # | الموضوع | الأسبوع | الأكواد |
|---|---|---|---|
| [01](01-foundations) | Correctness & Complexity | 1 | Duplicate detection، loop invariants، counterexamples |
| [02](02-divide-and-conquer) | Divide & Conquer، Recurrences، Master Theorem | 2–4 | Binary search، merge sort، max subarray، inversions |
| [03](03-dags-topological-sort) | DAGs & Topological Sorting | 4–5 | Kahn، DFS، validation |
| [04](04-strongly-connected-components) | Strongly Connected Components | 6 | Kosaraju، condensation |
| [05](05-shortest-paths) | Shortest Paths | 7–8 | Dijkstra (array / heap)، min-heap، Bellman–Ford |
| [06](06-greedy-and-mst) | Greedy & MST | 8–9 | Activity selection، Kruskal، Prim |
| [07](07-dynamic-programming-1) | Dynamic Programming I | 10 | Fibonacci، climbing stairs |
| [08](08-dynamic-programming-2) | Dynamic Programming II | 11 | Knapsack (fractional / 0-1)، LCS |
| [09](09-p-and-np) | P & NP | 12 | Verify vs solve، Hamiltonian cycle |
| [10](10-reductions-np-completeness) | Reductions & NP-Completeness ⚠️ | 12–13 | Independent set → vertex cover |

⚠️ فولدر 10 إضافة على أساس الـ course outline، مش من سلايدز المحاضرات.

## التشغيل

محتاج `g++` بيدعم C++17 (على Windows استخدم Git Bash أو WSL للسكريبت).

```bash
./run_all.sh                         # كل البرامج
./run_all.sh 05-shortest-paths       # موضوع واحد
g++ -std=c++17 06-greedy-and-mst/kruskal.cpp -o kruskal && ./kruskal   # ملف واحد
```

كل برنامج بيشغّل أمثلة المحاضرة ويتأكد من النتيجة بـ `assert`، فلو غيرت في الكود وكسرته هتعرف. (متشغلش بـ `-DNDEBUG` لأنه بيلغي الـ asserts.)

## ملخص التعقيدات

| الخوارزمية | Time | Extra space |
|---|---|---|
| Binary search (recursive) | O(log n) | O(log n) |
| Merge sort / inversions | O(n log n) | O(n) |
| Max subarray (D&C) | O(n log n) | O(log n) |
| Topological sort | O(V+E) | O(V) |
| Kosaraju | O(V+E) | O(V+E) |
| Dijkstra (array) | O(V²) | O(V) |
| Dijkstra (heap) | O((V+E) log V) | O(V+E) |
| Bellman–Ford | O(VE) | O(V) |
| Activity selection | O(n log n) | O(n) |
| Kruskal | O(E log E) | O(V+E) |
| Prim (lazy heap) | O(E log V) | O(V+E) |
| 0/1 Knapsack | O(nW) | O(nW) |
| LCS | O(mn) | O(mn) |

## إزاي تذاكر من الريبو
1. اقرا `README.md` بتاع الموضوع.
2. حل الـ trace على ورقة قبل ما تشوف الجدول.
3. اقرا الكود وشغّله.
4. غيّر الـ input وتوقع الناتج قبل التشغيل.
5. جاوب "اختبر نفسك".
