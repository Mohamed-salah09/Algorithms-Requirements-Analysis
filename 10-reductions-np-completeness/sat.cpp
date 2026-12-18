// SAT: the first NP-complete problem (Cook-Levin).
// A CNF formula is an AND of clauses; a clause is an OR of literals.
// Literal +v means variable v, -v means NOT v (variables are numbered from 1).
#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <random>
#include <vector>
using namespace std;

using Clause = vector<int>;
using CNF = vector<Clause>;

// VERIFY a certificate (assignment[v] for v = 1..n). Polynomial: O(total literals).
bool verify(const CNF& f, const vector<bool>& assignment) {
    for (const Clause& c : f) {
        bool ok = false;
        for (int lit : c)
            if (assignment[abs(lit)] == (lit > 0)) ok = true;
        if (!ok) return false;  // one false clause falsifies the formula
    }
    return true;
}

// SOLVE by trying all 2^n assignments. Exponential.
bool bruteForce(const CNF& f, int n, vector<bool>& out) {
    for (int mask = 0; mask < (1 << n); ++mask) {
        vector<bool> a(n + 1);
        for (int v = 1; v <= n; ++v) a[v] = mask >> (v - 1) & 1;
        if (verify(f, a)) {
            out = a;
            return true;
        }
    }
    return false;
}

// DPLL: backtracking with unit propagation. Still exponential in the worst case,
// but much faster in practice. val: 0 = unassigned, 1 = true, -1 = false.
bool dpll(const CNF& f, vector<int>& val) {
    bool changed = true;
    while (changed) {  // unit propagation
        changed = false;
        for (const Clause& c : f) {
            int unassigned = 0, lastLit = 0;
            bool satisfied = false;
            for (int lit : c) {
                int v = val[abs(lit)];
                if (v == 0) ++unassigned, lastLit = lit;
                else if ((v == 1) == (lit > 0)) satisfied = true;
            }
            if (satisfied) continue;
            if (unassigned == 0) return false;  // conflict
            if (unassigned == 1) {              // forced choice
                val[abs(lastLit)] = lastLit > 0 ? 1 : -1;
                changed = true;
            }
        }
    }
    int pick = 0;
    for (size_t v = 1; v < val.size(); ++v)
        if (val[v] == 0) { pick = v; break; }
    if (!pick) return true;  // all assigned and no conflict
    for (int choice : {1, -1}) {
        vector<int> copy = val;
        copy[pick] = choice;
        if (dpll(f, copy)) { val = copy; return true; }
    }
    return false;
}

int main() {
    // (x1 OR x2) AND (NOT x1 OR x3) AND (NOT x2 OR NOT x3)
    CNF f = {{1, 2}, {-1, 3}, {-2, -3}};
    vector<bool> a;
    assert(bruteForce(f, 3, a) && verify(f, a));
    vector<int> val(4, 0);
    assert(dpll(f, val));

    // Unsatisfiable: x AND NOT x
    CNF unsat = {{1}, {-1}};
    assert(!bruteForce(unsat, 1, a));
    vector<int> v1(2, 0);
    assert(!dpll(unsat, v1));

    // Random 3-CNF: DPLL must agree with brute force, and its model must verify.
    mt19937 rng(7);
    for (int t = 0; t < 2000; ++t) {
        int n = 1 + rng() % 6, m = 1 + rng() % 12;
        CNF g;
        for (int i = 0; i < m; ++i) {
            Clause c;
            for (int k = 0; k < 3; ++k) c.push_back((1 + rng() % n) * (rng() % 2 ? 1 : -1));
            g.push_back(c);
        }
        vector<bool> b;
        vector<int> d(n + 1, 0);
        bool sat = bruteForce(g, n, b);
        assert(dpll(g, d) == sat);
        if (sat) {
            vector<bool> model(n + 1);
            for (int v = 1; v <= n; ++v) model[v] = d[v] == 1;  // unassigned -> false
            assert(verify(g, model));
        }
    }
    cout << "SAT: verify, brute force and DPLL agree on 2000 random 3-CNF formulas\n";
}
