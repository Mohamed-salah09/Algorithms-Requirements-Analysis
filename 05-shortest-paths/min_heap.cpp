// Lecture 5: binary min-heap from scratch (0-based array).
// parent = (i-1)/2, left = 2i+1, right = 2i+2.  insert / extractMin: O(log n).
#include <cassert>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>
using namespace std;

class MinHeap {
    vector<int> a;

public:
    void insert(int key) {
        a.push_back(key);  // append: keeps the tree complete
        int i = (int)a.size() - 1;
        while (i > 0 && a[i] < a[(i - 1) / 2]) {  // sift up
            swap(a[i], a[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }

    int extractMin() {
        if (a.empty()) throw out_of_range("heap is empty");
        int top = a[0];
        a[0] = a.back();  // move the last leaf to the root
        a.pop_back();
        int n = a.size(), i = 0;
        while (true) {  // sift down
            int smallest = i, l = 2 * i + 1, r = 2 * i + 2;
            if (l < n && a[l] < a[smallest]) smallest = l;
            if (r < n && a[r] < a[smallest]) smallest = r;
            if (smallest == i) break;
            swap(a[i], a[smallest]);  // always with the SMALLER child
            i = smallest;
        }
        return top;
    }

    bool empty() const { return a.empty(); }
    const vector<int>& data() const { return a; }
};

int main() {
    MinHeap h;
    for (int x : {3, 6, 4, 9, 8, 7, 5}) h.insert(x);
    h.insert(2);
    assert((h.data() == vector<int>{2, 3, 4, 6, 8, 7, 5, 9}));
    assert(h.extractMin() == 2);
    assert((h.data() == vector<int>{3, 6, 4, 9, 8, 7, 5}));

    // STL version: priority_queue is a max-heap by default; greater<> flips it.
    using P = pair<long long, int>;
    priority_queue<P, vector<P>, greater<P>> pq;
    pq.push({5, 2});
    pq.push({1, 4});
    pq.push({5, 1});
    pq.push({3, 0});
    while (!pq.empty()) {
        auto [d, v] = pq.top();  // read first, pop() returns void
        pq.pop();
        cout << '(' << d << ',' << v << ") ";
    }
    cout << '\n';
}
