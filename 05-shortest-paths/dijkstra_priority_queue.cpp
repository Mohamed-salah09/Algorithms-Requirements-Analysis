// Lecture 5: Dijkstra with a lazy priority queue. O((V + E) log V).
#include <cassert>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <utility>
#include <vector>
using namespace std;
using ll = long long;
using Edge = pair<int, ll>;   // (neighbor, weight)
using State = pair<ll, int>;  // (distance, vertex): distance FIRST
const ll INF = numeric_limits<ll>::max() / 4;

vector<ll> dijkstra(const vector<vector<Edge>>& adj, int s, int& staleCount) {
    vector<ll> dist(adj.size(), INF);
    priority_queue<State, vector<State>, greater<State>> pq;
    dist[s] = 0;
    pq.push({0, s});
    staleCount = 0;

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u]) {  // stale entry: a better one was pushed later
            ++staleCount;
            continue;
        }
        for (auto [v, w] : adj[u]) {
            if (w > INF - d) continue;  // overflow guard
            ll candidate = d + w;
            if (candidate < dist[v]) {
                dist[v] = candidate;
                pq.push({candidate, v});  // no decrease-key: push a new entry
            }
        }
    }
    return dist;
}

int main() {
    vector<vector<Edge>> adj = {{{1, 7}, {2, 2}}, {{3, 2}}, {{1, 3}, {3, 8}, {4, 10}},
                                {{4, 4}, {5, 6}}, {{6, 3}}, {{6, 2}}, {}};
    int stale = 0;
    auto dist = dijkstra(adj, 0, stale);
    assert((dist == vector<ll>{0, 5, 2, 7, 11, 13, 14}));

    // Question 4 (P,Q,R,S): P->Q 5, P->R 1, R->Q 2, R->S 7, Q->S 1
    vector<vector<Edge>> q4 = {{{1, 5}, {2, 1}}, {{3, 1}}, {{1, 2}, {3, 7}}, {}};
    int stale4 = 0;
    auto d4 = dijkstra(q4, 0, stale4);
    assert((d4 == vector<ll>{0, 3, 1, 4}));
    assert(stale4 == 2);  // (5,Q) and (8,S)

    for (int v = 0; v < (int)dist.size(); ++v)
        cout << char('A' + v) << '=' << dist[v] << ' ';
    cout << "\nStale entries skipped: " << stale << '\n';
}
