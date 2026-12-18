// Lecture 2: count pairs i < j with a[i] > a[j] using a modified merge sort.
// O(n log n) instead of O(n^2).
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;

long long sortAndCount(vector<int>& a, int lo, int hi) {
    if (lo >= hi) return 0;
    int mid = lo + (hi - lo) / 2;
    long long count = sortAndCount(a, lo, mid) + sortAndCount(a, mid + 1, hi);

    vector<int> out;
    int i = lo, j = mid + 1;
    while (i <= mid && j <= hi) {
        if (a[i] <= a[j]) {
            out.push_back(a[i++]);  // taking from L adds no inversions
        } else {
            count += mid - i + 1;   // every element left in L is bigger than a[j]
            out.push_back(a[j++]);
        }
    }
    while (i <= mid) out.push_back(a[i++]);
    while (j <= hi) out.push_back(a[j++]);
    copy(out.begin(), out.end(), a.begin() + lo);
    return count;
}

long long countInversions(vector<int> a) {  // by value: caller's array unchanged
    return a.empty() ? 0 : sortAndCount(a, 0, (int)a.size() - 1);
}

int main() {
    assert(countInversions({2, 4, 1, 3}) == 3);
    assert(countInversions({3, 1, 2}) == 2);
    assert(countInversions({1, 2, 3}) == 0);
    assert(countInversions({4, 3, 2, 1}) == 6);  // n(n-1)/2
    cout << "Inversions in [2,4,1,3] = " << countInversions({2, 4, 1, 3}) << '\n';
}
