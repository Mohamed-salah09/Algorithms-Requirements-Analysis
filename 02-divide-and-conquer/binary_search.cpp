// Lecture 2: binary search. T(n) = T(n/2) + O(1) = Theta(log n).
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;

// Searches a[lo..hi] (inclusive). Returns the index of x or -1.
int binarySearch(const vector<int>& a, int lo, int hi, int x) {
    if (lo > hi) return -1;                 // base case: empty range
    int mid = lo + (hi - lo) / 2;           // divide (avoids overflow of lo+hi)
    if (a[mid] == x) return mid;
    if (a[mid] < x) return binarySearch(a, mid + 1, hi, x);  // conquer right
    return binarySearch(a, lo, mid - 1, x);                  // conquer left
}

int main() {
    vector<int> a = {2, 5, 8, 12, 16, 23, 38, 56};
    int n = a.size();
    assert(binarySearch(a, 0, n - 1, 23) == 5);
    assert(binarySearch(a, 0, n - 1, 2) == 0);
    assert(binarySearch(a, 0, n - 1, 56) == 7);
    assert(binarySearch(a, 0, n - 1, 7) == -1);
    cout << "23 found at index " << binarySearch(a, 0, n - 1, 23) << '\n';
}
