# 10 — Reductions & NP-Completeness

> ⚠️ **إضافة مش من المحاضرات.** دول أسابيع 12 و 13 في الـ outline ومفيش ليهم سلايدز كاملة لسه. راجع الفولدر ده مع محاضرة الدكتور لما تنزل.

الملف: [`independent_set_to_vertex_cover.cpp`](independent_set_to_vertex_cover.cpp)

## Polynomial-time reduction
`A ≤p B`: نحول أي input لمسألة A إلى input لمسألة B في وقت polynomial، والإجابة (Yes/No) تفضل هي هي.

معناها: **B على الأقل في صعوبة A**. لو B في P يبقى A في P.

## NP-Hard و NP-Complete
- **NP-Hard**: كل مسألة في NP تتحول ليها.
- **NP-Complete**: NP-Hard **و** هي نفسها في NP.
- **Cook–Levin**: SAT هي NP-Complete.

### تثبت إن X مسألة NP-Complete إزاي؟
1. أثبت إن X في NP (فيه verifier polynomial).
2. اختار مسألة Y معروف إنها NP-Complete.
3. اعمل reduction **من Y إلى X** (مش العكس).
4. أثبت: إجابة Y هي Yes **لو وبس لو** إجابة X هي Yes.

## المثال في الكود
- **Independent set**: مجموعة vertices مفيش بينها edges.
- **Vertex cover**: مجموعة vertices بتلمس كل edge.

`S` independent ⇔ `V − S` vertex cover.
يبقى "independent set حجمها ≥ k؟" = "vertex cover حجمها ≤ n − k؟"

`hasIndependentSet` هي الـ reduction نفسها (سطر واحد)، و `hasVertexCover` solver بالـ brute force.

على cycle من 5: أكبر independent set = 2 وأصغر vertex cover = 3.
