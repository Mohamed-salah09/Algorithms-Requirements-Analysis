// Lecture 5: Dijkstra with an array scan. O(V^2). Weights must be >= 0.
#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <string>
#include <utility>
#include <vector>
using namespace std;
using ll = long long;
using Graph = vector<vector<pair<int, ll>>>;  // (neighbor, weight)
const ll INF = numeric_limits<ll>::max() / 4;

void dijkstra(const Graph& adj, int s, vector<ll>& dist, vector<int>& parent) {
    int n = adj.size();
    dist.assign(n, INF);
    parent.assign(n, -1);
    vector<bool> visited(n, false);
    dist[s] = 0;

    for (int round = 0; round < n; ++round) {
        int u = -1;  // scan: closest unvisited vertex
        for (int v = 0; v < n; ++v)
            if (!visited[v] && (u == -1 || dist[v] < dist[u])) u = v;
        if (u == -1 || dist[u] == INF) break;  // the rest is unreachable
        visited[u] = true;                     // finalize

        for (auto [v, w] : adj[u]) {  // relax
            if (visited[v] || w > INF - dist[u]) continue;
            ll candidate = dist[u] + w;
            if (candidate < dist[v]) {
                dist[v] = candidate;
                parent[v] = u;
            }
        }
    }
}

// Follow parent[] from the target back to the source, then reverse.
string pathTo(int t, const vector<ll>& dist, const vector<int>& parent) {
    if (dist[t] == INF) return "unreachable";
    string s;
    for (int v = t; v != -1; v = parent[v]) s += char('A' + v);
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    // A->B 7, A->C 2, C->B 3, C->D 8, C->E 10, B->D 2, D->E 4, D->F 6, E->G 3, F->G 2
    Graph adj = {{{1, 7}, {2, 2}}, {{3, 2}}, {{1, 3}, {3, 8}, {4, 10}},
                 {{4, 4}, {5, 6}}, {{6, 3}}, {{6, 2}}, {}};
    vector<ll> dist;
    vector<int> parent;
    dijkstra(adj, 0, dist, parent);

    assert((dist == vector<ll>{0, 5, 2, 7, 11, 13, 14}));
    assert(pathTo(6, dist, parent) == "ACBDEG");

    for (int v = 0; v < (int)adj.size(); ++v)
        cout << char('A' + v) << ": dist " << dist[v] << ", path "
             << pathTo(v, dist, parent) << '\n';
}
