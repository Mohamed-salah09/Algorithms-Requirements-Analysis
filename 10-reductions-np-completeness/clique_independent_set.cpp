// Reduction: Clique <=p Independent Set via the complement graph.
// S is a clique in G  <=>  S is an independent set in the complement of G.
#include <cassert>
#include <iostream>
#include <random>
#include <vector>
using namespace std;

using Matrix = vector<vector<bool>>;

Matrix complement(const Matrix& g) {  // O(n^2): the whole reduction
    int n = g.size();
    Matrix c(n, vector<bool>(n, false));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (i != j) c[i][j] = !g[i][j];
    return c;
}

// Brute force over subsets: is there a set of k vertices that are pairwise
// adjacent (wantEdges = true) or pairwise non-adjacent (false)?
bool exists(const Matrix& g, int k, bool wantEdges) {
    int n = g.size();
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (__builtin_popcount(mask) != k) continue;
        bool ok = true;
        for (int i = 0; i < n && ok; ++i)
            for (int j = i + 1; j < n && ok; ++j)
                if ((mask >> i & 1) && (mask >> j & 1) && g[i][j] != wantEdges) ok = false;
        if (ok) return true;
    }
    return false;
}

bool hasClique(const Matrix& g, int k) { return exists(g, k, true); }
bool hasIndependentSet(const Matrix& g, int k) { return exists(g, k, false); }

int main() {
    mt19937 rng(3);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + rng() % 7;
        Matrix g(n, vector<bool>(n, false));
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) g[i][j] = g[j][i] = rng() % 2;
        for (int k = 1; k <= n; ++k)
            assert(hasClique(g, k) == hasIndependentSet(complement(g), k));
    }
    cout << "Clique(G, k) == IndependentSet(complement(G), k) on 300 random graphs\n";
}
