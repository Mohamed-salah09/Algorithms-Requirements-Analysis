// Lecture 2: merge sort. T(n) = 2T(n/2) + n = Theta(n log n).
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;

// Merge the sorted halves a[lo..mid] and a[mid+1..hi].
void mergeHalves(vector<int>& a, int lo, int mid, int hi) {
    vector<int> out;
    out.reserve(hi - lo + 1);
    int i = lo, j = mid + 1;
    while (i <= mid && j <= hi)
        out.push_back(a[i] <= a[j] ? a[i++] : a[j++]);  // <= keeps it stable
    while (i <= mid) out.push_back(a[i++]);
    while (j <= hi) out.push_back(a[j++]);
    copy(out.begin(), out.end(), a.begin() + lo);
}

void mergeSort(vector<int>& a, int lo, int hi) {
    if (lo >= hi) return;          // 0 or 1 element is already sorted
    int mid = lo + (hi - lo) / 2;  // divide
    mergeSort(a, lo, mid);         // conquer
    mergeSort(a, mid + 1, hi);
    mergeHalves(a, lo, mid, hi);   // combine: O(n)
}

int main() {
    vector<int> a = {38, 27, 43, 3, 9, 82, 10};
    mergeSort(a, 0, (int)a.size() - 1);
    assert((a == vector<int>{3, 9, 10, 27, 38, 43, 82}));
    for (int x : a) cout << x << ' ';
    cout << '\n';
}
