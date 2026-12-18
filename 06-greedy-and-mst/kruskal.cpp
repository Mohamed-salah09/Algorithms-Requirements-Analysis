// Lecture 7: Kruskal's MST with Disjoint Set Union. O(E log E).
#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
using namespace std;

struct Edge {
    char u, v;
    int w;
};

class DSU {
    vector<int> parent, sz;

public:
    explicit DSU(int n) : parent(n), sz(n, 1) { iota(parent.begin(), parent.end(), 0); }

    int find(int x) {  // path compression
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }

    bool unite(int a, int b) {  // union by size; false = same group already
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

// Vertices are 'A', 'B', ... (n of them). The graph must be connected.
vector<Edge> kruskal(int n, vector<Edge> edges) {
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) { return a.w < b.w; });
    DSU dsu(n);
    vector<Edge> mst;
    for (const Edge& e : edges) {
        if (dsu.unite(e.u - 'A', e.v - 'A')) mst.push_back(e);  // no cycle
        if ((int)mst.size() == n - 1) break;
    }
    return mst;
}

int main() {
    vector<Edge> g = {{'F', 'G', 1}, {'E', 'F', 2}, {'B', 'C', 3}, {'A', 'B', 4}, {'A', 'C', 5},
                      {'B', 'D', 8}, {'C', 'D', 9}, {'C', 'E', 10}, {'D', 'E', 11}, {'D', 'F', 12}};
    int total = 0;
    for (const Edge& e : kruskal(7, g)) {
        cout << e.u << e.v << '(' << e.w << ") ";
        total += e.w;
    }
    cout << "\nMST weight = " << total << '\n';
    assert(total == 28 && kruskal(7, g).size() == 6);
}
