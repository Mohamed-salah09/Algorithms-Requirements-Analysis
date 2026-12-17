# 04 — Strongly Connected Components (Kosaraju)

الملف: [`kosaraju.cpp`](kosaraju.cpp)

## التعريف
- **Mutually reachable**: فيه مسار `u ⇝ v` و `v ⇝ u`.
- **SCC**: أكبر مجموعة (**maximal**) كل vertex فيها يوصل لكل التانيين.
- vertex لوحده ممكن يكون SCC.
- **Weakly connected** = متصل لو تجاهلنا الاتجاهات. `a→b→c` weakly connected لكن فيه 3 SCCs.

## جراف المحاضرة G
`A→B, B→C, C→A, B→E, C→D, D→E, E→F, F→D, F→G, G→H, H→G`

الـ SCCs: `{A,B,C}` · `{D,E,F}` · `{G,H}`

## Kosaraju: 3 خطوات
1. **`finishDFS`** على G: ضيف كل vertex لـ `order` لما يخلص.
2. **`transpose`**: اعكس كل edge. الـ SCCs مبتتغيرش.
3. **`collectDFS`** على Gᵀ بترتيب `order` **من الآخر للأول**. كل DFS tree جديدة = SCC.

### ليه بتشتغل؟
آخر vertex خلص بيكون في **source SCC** في الجراف الأصلي. بعد عكس الأسهم الـ SCC دي بقت **sink**، فالـ DFS مش هيقدر يخرج براها. وبعدها كل SCC جديدة أسهمها الخارجة رايحة لمناطق اتزارت خلاص فبتتجاهل.

### Trace
- المرور الأول من A: ترتيب الانتهاء `H G F E D C B A`
- المرور التاني بالترتيب `A B C D E F G H`:
  - من A: `A → C → B` ⇒ `{A,B,C}`
  - من D: `D → F → E` ⇒ `{D,E,F}`
  - من G: `G → H` ⇒ `{G,H}`

## Condensation graph — `condensation`
- كل SCC تبقى vertex واحد (`id[v]` = رقم المكون).
- الـ edges الداخلية تتشال، والمتكررة تتدمج (عشان كده استخدمنا `set`).
- G بيتحول لـ `S1 → S2 → S3`.
- **دايماً DAG**: لو فيه cycle بين مكونين كانوا بقوا مكون واحد. وبالتالي تقدر تعمله topological sort، و Kosaraju أصلاً بيطلع المكونات بالترتيب ده.

## التعقيد
- Time **O(V+E)** (مرورين DFS + بناء الـ transpose).
- Memory: الجرافين O(V+E)، و visited/order/stack O(V).

## تطبيق
الـ circular imports بين modules: أي SCC فيها أكتر من module (أو module بيعمل import لنفسه) هي dependency دائرية.

## اختبر نفسك
الجراف `1→2, 2→1, 2→3, 3→4, 4→5, 5→3`: إيه الـ SCCs؟

<details><summary>الإجابة</summary>

`S1={1,2}` و `S2={3,4,5}` و `S1 → S2`.
</details>
