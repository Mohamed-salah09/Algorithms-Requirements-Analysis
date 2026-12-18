// Lecture 5, part F: Bellman-Ford handles negative edges. O(V * E).
// (The lecture gives the idea; this full implementation was added.)
#include <cassert>
#include <iostream>
#include <limits>
#include <vector>
using namespace std;
using ll = long long;
const ll INF = numeric_limits<ll>::max() / 4;

struct Edge {
    int u, v;
    ll w;
};

// Returns false if a negative cycle is reachable from s.
bool bellmanFord(int n, const vector<Edge>& edges, int s, vector<ll>& dist) {
    dist.assign(n, INF);
    dist[s] = 0;
    for (int pass = 1; pass <= n - 1; ++pass) {  // V-1 full passes
        bool changed = false;
        for (const Edge& e : edges)
            if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
                changed = true;
            }
        if (!changed) break;  // early exit: nothing can change any more
    }
    for (const Edge& e : edges)  // extra pass: still improvable => negative cycle
        if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v]) return false;
    return true;
}

int main() {
    // S=0, A=1, B=2, C=3: S->A 3, S->B 4, B->A -2, A->C 1
    vector<Edge> g = {{0, 1, 3}, {0, 2, 4}, {2, 1, -2}, {1, 3, 1}};
    vector<ll> dist;
    assert(bellmanFord(4, g, 0, dist));
    assert((dist == vector<ll>{0, 2, 4, 3}));  // Dijkstra would give A=3, C=4
    cout << "S=0 A=" << dist[1] << " B=" << dist[2] << " C=" << dist[3] << '\n';

    // Negative cycle: X->Y 2, Y->Z -3, Z->X 0
    vector<Edge> cycle = {{0, 1, 2}, {1, 2, -3}, {2, 0, 0}};
    vector<ll> d2;
    assert(!bellmanFord(3, cycle, 0, d2));
    cout << "Negative cycle detected\n";
}
