// Supplementary (weeks 12-13 of the outline; no lecture slides yet).
// Polynomial-time reduction: Independent Set <=p Vertex Cover.
// S is an independent set of G  <=>  V - S is a vertex cover of G.
// So "independent set of size >= k?" == "vertex cover of size <= n - k?".
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;

struct Graph {
    int n;
    vector<pair<int, int>> edges;
};

// Solver for the target problem (brute force, small n only).
bool hasVertexCover(const Graph& g, int k) {
    for (int mask = 0; mask < (1 << g.n); ++mask) {
        if (__builtin_popcount(mask) > k) continue;
        bool covers = true;
        for (auto [u, v] : g.edges)
            if (!(mask >> u & 1) && !(mask >> v & 1)) covers = false;
        if (covers) return true;
    }
    return false;
}

// The reduction: transform the input (here only k changes), then call the solver.
bool hasIndependentSet(const Graph& g, int k) {
    if (k > g.n) return false;
    return hasVertexCover(g, g.n - k);
}

int main() {
    Graph cycle5 = {5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 0}}};
    assert(hasIndependentSet(cycle5, 2));
    assert(!hasIndependentSet(cycle5, 3));
    assert(hasVertexCover(cycle5, 3));
    assert(!hasVertexCover(cycle5, 2));
    cout << "C5: max independent set = 2, min vertex cover = 3\n";
}
