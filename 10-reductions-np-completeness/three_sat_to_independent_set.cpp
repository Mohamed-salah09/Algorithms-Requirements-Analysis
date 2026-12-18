// Classic reduction: 3-SAT <=p Independent Set.
// For a formula with m clauses build a graph with 3 vertices per clause:
//   * the 3 vertices of one clause form a triangle (pick at most one per clause);
//   * a vertex for literal x is joined to every vertex for literal NOT x.
// The formula is satisfiable  <=>  the graph has an independent set of size m.
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <random>
#include <utility>
#include <vector>
using namespace std;

using Clause = vector<int>;  // exactly 3 literals, +v / -v
using CNF = vector<Clause>;

struct Graph {
    int n;
    vector<pair<int, int>> edges;
};

Graph reduce(const CNF& f) {
    Graph g{(int)f.size() * 3, {}};
    for (int c = 0; c < (int)f.size(); ++c) {
        int a = 3 * c;
        g.edges.push_back({a, a + 1});  // triangle inside the clause
        g.edges.push_back({a, a + 2});
        g.edges.push_back({a + 1, a + 2});
    }
    for (int i = 0; i < g.n; ++i)
        for (int j = i + 1; j < g.n; ++j)
            if (i / 3 != j / 3 && f[i / 3][i % 3] == -f[j / 3][j % 3])
                g.edges.push_back({i, j});  // conflicting literals
    return g;
}

// Brute-force solver for the target problem (small graphs only).
bool hasIndependentSet(const Graph& g, int k, vector<int>* out = nullptr) {
    for (int mask = 0; mask < (1 << g.n); ++mask) {
        if (__builtin_popcount(mask) != k) continue;
        bool ok = true;
        for (auto [u, v] : g.edges)
            if ((mask >> u & 1) && (mask >> v & 1)) ok = false;
        if (ok) {
            if (out)
                for (int v = 0; v < g.n; ++v)
                    if (mask >> v & 1) out->push_back(v);
            return true;
        }
    }
    return false;
}

bool satisfiable(const CNF& f, int vars) {  // direct brute force, for checking
    for (int mask = 0; mask < (1 << vars); ++mask) {
        bool all = true;
        for (const Clause& c : f) {
            bool ok = false;
            for (int lit : c)
                if ((mask >> (abs(lit) - 1) & 1) == (lit > 0)) ok = true;
            all = all && ok;
        }
        if (all) return true;
    }
    return false;
}

int main() {
    // (x1 OR x2 OR x3) AND (NOT x1 OR NOT x2 OR x3): satisfiable
    CNF yes = {{1, 2, 3}, {-1, -2, 3}};
    vector<int> chosen;
    assert(hasIndependentSet(reduce(yes), 2, &chosen));
    cout << "Satisfiable formula -> independent set of size 2, vertices:";
    for (int v : chosen) cout << ' ' << v;
    cout << '\n';

    // All 8 sign patterns over x1,x2,x3 are unsatisfiable together.
    CNF no;
    for (int s = 0; s < 8; ++s)
        no.push_back({s & 1 ? 1 : -1, s & 2 ? 2 : -2, s & 4 ? 3 : -3});
    assert(!satisfiable(no, 3));

    mt19937 rng(11);
    for (int t = 0; t < 300; ++t) {  // random check: both sides must agree
        int vars = 1 + rng() % 4, m = 1 + rng() % 4;
        CNF f;
        for (int i = 0; i < m; ++i) {
            Clause c;
            for (int k = 0; k < 3; ++k) c.push_back((1 + rng() % vars) * (rng() % 2 ? 1 : -1));
            f.push_back(c);
        }
        assert(satisfiable(f, vars) == hasIndependentSet(reduce(f), m));
    }
    cout << "Reduction verified on 300 random formulas\n";
}
