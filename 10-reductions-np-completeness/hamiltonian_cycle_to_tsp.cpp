// Reduction: Hamiltonian Cycle <=p Traveling Salesman (decision version).
// Build a COMPLETE graph on the same vertices: weight 1 if the edge exists in G, else 2.
// G has a Hamiltonian cycle  <=>  the new graph has a tour of total cost <= n.
#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>
using namespace std;

using Matrix = vector<vector<int>>;

Matrix reduce(const vector<vector<bool>>& g) {
    int n = g.size();
    Matrix w(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (i != j) w[i][j] = g[i][j] ? 1 : 2;
    return w;
}

// TSP decision, brute force over (n-1)! tours: is there a tour of cost <= bound?
bool hasTour(const Matrix& w, int bound) {
    int n = w.size();
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    do {
        int cost = 0;
        for (int i = 0; i < n; ++i) cost += w[p[i]][p[(i + 1) % n]];
        if (cost <= bound) return true;
    } while (next_permutation(p.begin() + 1, p.end()));
    return false;
}

bool hasHamiltonianCycle(const vector<vector<bool>>& g) {  // direct check
    int n = g.size();
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    do {
        bool ok = true;
        for (int i = 0; i < n; ++i)
            if (!g[p[i]][p[(i + 1) % n]]) ok = false;
        if (ok) return true;
    } while (next_permutation(p.begin() + 1, p.end()));
    return false;
}

int main() {
    mt19937 rng(9);
    int yes = 0, no = 0;
    for (int t = 0; t < 400; ++t) {
        int n = 3 + rng() % 4;  // n >= 3 so a cycle makes sense
        vector<vector<bool>> g(n, vector<bool>(n, false));
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) g[i][j] = g[j][i] = rng() % 3 != 0;
        bool h = hasHamiltonianCycle(g);
        assert(h == hasTour(reduce(g), n));
        (h ? yes : no)++;
    }
    cout << "Hamiltonian cycle <=> TSP tour of cost <= n on 400 graphs ("
         << yes << " yes, " << no << " no)\n";
}
