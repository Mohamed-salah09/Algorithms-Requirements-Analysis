// P and NP lecture: Hamiltonian cycle. Checking is fast, searching is expensive.
#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
using Matrix = vector<vector<bool>>;  // undirected simple graph

// Certificate = order of the vertices. Polynomial time.
bool verifyCycle(const Matrix& g, const vector<int>& cycle) {
    int n = g.size();
    if (n < 3 || (int)cycle.size() != n) return false;
    vector<bool> seen(n, false);
    for (int v : cycle) {
        if (v < 0 || v >= n || seen[v]) return false;  // every vertex exactly once
        seen[v] = true;
    }
    for (int i = 0; i < n; ++i)
        if (!g[cycle[i]][cycle[(i + 1) % n]]) return false;  // includes last->first
    return true;
}

// Try all orderings that start at vertex 0: (n-1)! of them.
bool findCycle(const Matrix& g, vector<int>& out) {
    vector<int> p(g.size());
    iota(p.begin(), p.end(), 0);
    if (p.size() < 3) return false;
    do {
        if (verifyCycle(g, p)) {
            out = p;
            return true;
        }
    } while (next_permutation(p.begin() + 1, p.end()));
    return false;
}

int main() {
    Matrix g(5, vector<bool>(5, false));
    auto edge = [&](int a, int b) { g[a][b] = g[b][a] = true; };
    edge(0, 1); edge(1, 2); edge(2, 3); edge(3, 4); edge(4, 0); edge(1, 3);

    assert(verifyCycle(g, {0, 1, 2, 3, 4}));
    assert(!verifyCycle(g, {0, 2, 1, 3, 4}));
    vector<int> found;
    assert(findCycle(g, found) && verifyCycle(g, found));

    cout << "Cycle:";
    for (int v : found) cout << ' ' << char('A' + v);
    cout << " A\n";
}
