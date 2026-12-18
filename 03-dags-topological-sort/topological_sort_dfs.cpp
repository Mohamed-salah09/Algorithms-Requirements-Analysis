// Lecture 3: DFS topological sort (reverse finishing order) with cycle detection.
#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
using Graph = vector<vector<int>>;

enum State { UNVISITED, VISITING, FINISHED };

// Returns false as soon as a back edge (cycle) is found.
bool visit(const Graph& g, int u, vector<State>& state, vector<int>& finish) {
    state[u] = VISITING;  // u is on the current recursion path
    for (int v : g[u]) {
        if (state[v] == VISITING) return false;  // back edge -> cycle
        if (state[v] == UNVISITED && !visit(g, v, state, finish)) return false;
    }
    state[u] = FINISHED;
    finish.push_back(u);  // record at FINISH time, not at discovery
    return true;
}

// On success fills `order`; on a cycle returns false and leaves it empty.
bool topologicalSort(const Graph& g, vector<int>& order) {
    vector<State> state(g.size(), UNVISITED);
    vector<int> finish;
    order.clear();
    for (int u = 0; u < (int)g.size(); ++u)  // covers disconnected parts
        if (state[u] == UNVISITED && !visit(g, u, state, finish)) return false;
    order.assign(finish.rbegin(), finish.rend());
    return true;
}

int main() {
    // Graph D (A..F): A->B, A->C, B->D, C->D, D->E, F->E
    Graph d = {{1, 2}, {3}, {3}, {4}, {}, {4}};
    vector<int> order;
    assert(topologicalSort(d, order));
    string s;
    for (int v : order) s += char('A' + v);
    assert(s == "FACBDE");

    Graph cyclic = {{1}, {2}, {0}};  // X->Y->Z->X
    vector<int> none;
    assert(!topologicalSort(cyclic, none) && none.empty());

    cout << "Graph D order: " << s << "\nCycle detected in X->Y->Z->X\n";
}
