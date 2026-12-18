// Lecture 4: Kosaraju's algorithm + condensation graph. O(V + E).
#include <algorithm>
#include <cassert>
#include <iostream>
#include <set>
#include <string>
#include <vector>
using namespace std;
using Graph = vector<vector<int>>;

// First pass: record each vertex when it FINISHES.
void finishDFS(const Graph& g, int v, vector<bool>& visited, vector<int>& order) {
    visited[v] = true;
    for (int u : g[v])
        if (!visited[u]) finishDFS(g, u, visited, order);
    order.push_back(v);
}

// Second pass: everything reached in the transpose is one SCC.
void collectDFS(const Graph& gt, int v, vector<bool>& visited, vector<int>& comp) {
    visited[v] = true;
    comp.push_back(v);
    for (int u : gt[v])
        if (!visited[u]) collectDFS(gt, u, visited, comp);
}

Graph transpose(const Graph& g) {
    Graph gt(g.size());
    for (int v = 0; v < (int)g.size(); ++v)
        for (int u : g[v]) gt[u].push_back(v);  // v->u becomes u->v
    return gt;
}

// Components come out in topological order of the condensation graph.
vector<vector<int>> kosaraju(const Graph& g) {
    int n = g.size();
    vector<bool> visited(n, false);
    vector<int> order;
    for (int v = 0; v < n; ++v)
        if (!visited[v]) finishDFS(g, v, visited, order);

    Graph gt = transpose(g);
    visited.assign(n, false);  // reset before the second pass
    vector<vector<int>> components;
    for (auto it = order.rbegin(); it != order.rend(); ++it)
        if (!visited[*it]) {
            vector<int> comp;
            collectDFS(gt, *it, visited, comp);
            sort(comp.begin(), comp.end());
            components.push_back(comp);
        }
    return components;
}

// One vertex per SCC; parallel edges are merged.
Graph condensation(const Graph& g, const vector<vector<int>>& comps) {
    vector<int> id(g.size());
    for (int c = 0; c < (int)comps.size(); ++c)
        for (int v : comps[c]) id[v] = c;

    vector<set<int>> edges(comps.size());
    for (int v = 0; v < (int)g.size(); ++v)
        for (int u : g[v])
            if (id[v] != id[u]) edges[id[v]].insert(id[u]);  // drop internal edges

    Graph dag;
    for (auto& s : edges) dag.emplace_back(s.begin(), s.end());
    return dag;
}

int main() {
    // Graph G (A..H): A->B, B->C, C->A, B->E, C->D, D->E, E->F, F->D, F->G, G->H, H->G
    Graph g = {{1}, {2, 4}, {0, 3}, {4}, {5}, {3, 6}, {7}, {6}};
    auto comps = kosaraju(g);
    assert((comps == vector<vector<int>>{{0, 1, 2}, {3, 4, 5}, {6, 7}}));

    Graph dag = condensation(g, comps);
    assert((dag == Graph{{1}, {2}, {}}));  // S1 -> S2 -> S3

    for (int c = 0; c < (int)comps.size(); ++c) {
        cout << 'S' << c + 1 << " = {";
        for (int v : comps[c]) cout << ' ' << char('A' + v);
        cout << " }  edges to:";
        for (int d : dag[c]) cout << " S" << d + 1;
        cout << '\n';
    }
}
