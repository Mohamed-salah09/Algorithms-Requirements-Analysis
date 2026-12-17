// Lecture 3: Kahn's algorithm (BFS on in-degrees). O(V + E).
#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;
using Graph = vector<vector<int>>;

// Plain FIFO queue. If the result has fewer than V vertices, there is a cycle.
vector<int> kahn(const Graph& g) {
    int n = g.size();
    vector<int> indeg(n, 0), order;
    for (int u = 0; u < n; ++u)
        for (int v : g[u]) ++indeg[v];

    queue<int> q;
    for (int v = 0; v < n; ++v)
        if (indeg[v] == 0) q.push(v);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : g[u])
            if (--indeg[v] == 0) q.push(v);  // last prerequisite finished
    }
    return order;
}

// "Smallest available label first": min-heap. O((V + E) log V).
vector<int> kahnSmallestFirst(const Graph& g) {
    int n = g.size();
    vector<int> indeg(n, 0), order;
    for (int u = 0; u < n; ++u)
        for (int v : g[u]) ++indeg[v];

    priority_queue<int, vector<int>, greater<int>> q;
    for (int v = 0; v < n; ++v)
        if (indeg[v] == 0) q.push(v);

    while (!q.empty()) {
        int u = q.top();
        q.pop();
        order.push_back(u);
        for (int v : g[u])
            if (--indeg[v] == 0) q.push(v);
    }
    return order;
}

string letters(const vector<int>& order, char first) {
    string s;
    for (int v : order) s += char(first + v);
    return s;
}

int main() {
    // Graph K: 5->0, 5->2, 4->0, 4->1, 2->3, 3->1
    Graph k = {{}, {}, {3}, {1}, {0, 1}, {0, 2}};
    assert((kahn(k) == vector<int>{4, 5, 0, 2, 3, 1}));

    // Graph E (P..U): P->R, Q->R, Q->S, R->T, S->T, S->U
    Graph e = {{2}, {2, 3}, {4}, {4, 5}, {}, {}};
    assert(letters(kahnSmallestFirst(e), 'P') == "PQRSTU");

    // Graph D (A..F): A->B, A->C, B->D, C->D, D->E, F->E
    Graph d = {{1, 2}, {3}, {3}, {4}, {}, {4}};
    assert(letters(kahnSmallestFirst(d), 'A') == "ABCDFE");

    // Graph C (W..Z) has a cycle X->Y->Z->X
    Graph c = {{1}, {2}, {3}, {1}};
    assert(kahn(c).size() == 1);  // only W can be processed

    cout << "Graph K order:";
    for (int v : kahn(k)) cout << ' ' << v;
    cout << "\nGraph C has a cycle: processed " << kahn(c).size() << " of 4\n";
}
