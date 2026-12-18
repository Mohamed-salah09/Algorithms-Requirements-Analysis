// Lecture 3: check that an ordering is a valid topological order. O(V + E).
#include <cassert>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

// Vertices are the letters 'A', 'B', ... ; `order` lists each exactly once.
bool isValidOrder(int n, const vector<pair<char, char>>& edges, const string& order) {
    if ((int)order.size() != n) return false;
    vector<int> pos(n, -1);
    for (int i = 0; i < n; ++i) {
        int v = order[i] - 'A';
        if (v < 0 || v >= n || pos[v] != -1) return false;  // unknown or repeated
        pos[v] = i;
    }
    for (auto [u, v] : edges)
        if (pos[u - 'A'] > pos[v - 'A']) return false;  // one bad edge is enough
    return true;
}

int main() {
    // Graph G2
    vector<pair<char, char>> g2 = {{'A', 'C'}, {'B', 'C'}, {'B', 'D'},
                                   {'C', 'E'}, {'D', 'E'}, {'E', 'F'}};
    assert(isValidOrder(6, g2, "ABCDEF"));
    assert(isValidOrder(6, g2, "BDACEF"));
    assert(!isValidOrder(6, g2, "CABDEF"));  // P: breaks A->C
    assert(isValidOrder(6, g2, "BADCEF"));   // Q: valid
    assert(!isValidOrder(6, g2, "ACBDEF"));  // R: breaks B->C
    cout << "Ordering checks for G2 passed\n";
}
