// Lecture 9: fractional knapsack is GREEDY (best value/weight first). O(n log n).
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>
using namespace std;

struct Item {
    double weight, value;  // weight > 0
};

double fractionalKnapsack(vector<Item> items, double capacity) {
    sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return a.value / a.weight > b.value / b.weight;
    });
    double total = 0;
    for (const Item& it : items) {
        if (capacity <= 0) break;
        double take = min(it.weight, capacity);  // whole item, or what fits
        total += it.value * (take / it.weight);
        capacity -= take;
    }
    return total;
}

int main() {
    vector<Item> items = {{10, 60}, {20, 100}, {30, 120}};  // A, B, C
    double best = fractionalKnapsack(items, 50);
    assert(fabs(best - 240) < 1e-9);  // A + B + 2/3 of C
    cout << "Maximum value = " << best << '\n';
}
