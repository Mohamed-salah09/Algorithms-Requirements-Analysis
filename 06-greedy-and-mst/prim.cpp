// Lecture 7: Prim's MST with a min-priority queue. O(E log V).
#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>
using namespace std;
using Graph = vector<vector<pair<int, int>>>;  // (neighbor, weight)
using Item = tuple<int, int, int>;             // (weight, from, to)

vector<Item> prim(const Graph& g, int start) {
    vector<bool> inTree(g.size(), false);
    priority_queue<Item, vector<Item>, greater<Item>> pq;
    vector<Item> mst;

    auto add = [&](int u) {
        inTree[u] = true;
        for (auto [v, w] : g[u])
            if (!inTree[v]) pq.push({w, u, v});
    };

    add(start);
    while (!pq.empty() && mst.size() + 1 < g.size()) {
        auto [w, u, v] = pq.top();
        pq.pop();
        if (inTree[v]) continue;  // both ends inside: would make a cycle
        mst.push_back({w, u, v});
        add(v);
    }
    return mst;
}

int main() {
    Graph g(7);
    auto edge = [&](char a, char b, int w) {  // undirected
        g[a - 'A'].push_back({b - 'A', w});
        g[b - 'A'].push_back({a - 'A', w});
    };
    edge('F', 'G', 1);  edge('E', 'F', 2);  edge('B', 'C', 3);   edge('A', 'B', 4);
    edge('A', 'C', 5);  edge('B', 'D', 8);  edge('C', 'D', 9);   edge('C', 'E', 10);
    edge('D', 'E', 11); edge('D', 'F', 12);

    int total = 0;
    vector<int> weights;
    for (auto [w, u, v] : prim(g, 0)) {
        cout << char('A' + u) << char('A' + v) << '(' << w << ") ";
        total += w;
        weights.push_back(w);
    }
    cout << "\nMST weight = " << total << '\n';
    assert(total == 28);
    assert((weights == vector<int>{4, 3, 8, 10, 2, 1}));  // AB BC BD CE EF FG
}
