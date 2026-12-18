// P and NP lecture: verifying a certificate vs searching for one.
// Decision problem: is there a subset with weight <= capacity and value >= target?
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;

struct Item {
    int weight, value;
};

// VERIFY one proposal (certificate = item indices). Polynomial: O(n).
bool verify(const vector<Item>& items, const vector<int>& certificate, int capacity, int target) {
    vector<bool> used(items.size(), false);
    long long w = 0, v = 0;
    for (int i : certificate) {
        if (i < 0 || i >= (int)items.size() || used[i]) return false;  // malformed
        used[i] = true;
        w += items[i].weight;
        v += items[i].value;
    }
    return w <= capacity && v >= target;
}

// SOLVE by trying all 2^n subsets. Exponential (use only for small n < 31).
bool solveByBruteForce(const vector<Item>& items, int capacity, int target, vector<int>& out) {
    int n = items.size();
    for (int mask = 0; mask < (1 << n); ++mask) {
        vector<int> subset;
        for (int i = 0; i < n; ++i)
            if (mask & (1 << i)) subset.push_back(i);
        if (verify(items, subset, capacity, target)) {
            out = subset;
            return true;
        }
    }
    return false;
}

int main() {
    vector<Item> items = {{2, 3}, {3, 4}, {4, 5}};  // A, B, C
    assert(verify(items, {0, 1}, 5, 6));   // {A,B}: valid
    assert(!verify(items, {1, 2}, 5, 6));  // {B,C}: too heavy
    vector<int> found;
    assert(solveByBruteForce(items, 5, 6, found) && (found == vector<int>{0, 1}));
    assert(!solveByBruteForce(items, 5, 8, found));

    cout << "{A,B} verifies; no subset reaches value 8 within weight 5\n";
}
