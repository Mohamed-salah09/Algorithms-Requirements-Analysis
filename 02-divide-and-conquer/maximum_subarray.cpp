// Lecture 2: maximum subarray. T(n) = 2T(n/2) + O(n) = Theta(n log n).
#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <vector>
using namespace std;

struct Result {
    long long sum;
    int left, right;  // inclusive indices
};

// Best subarray that contains both a[mid] and a[mid+1].
Result maxCrossing(const vector<int>& a, int lo, int mid, int hi) {
    long long run = 0, bestL = LLONG_MIN, bestR = LLONG_MIN;
    int l = mid, r = mid + 1;
    for (int i = mid; i >= lo; --i) {  // scan leftward from mid
        run += a[i];
        if (run > bestL) bestL = run, l = i;
    }
    run = 0;
    for (int j = mid + 1; j <= hi; ++j) {  // scan rightward from mid+1
        run += a[j];
        if (run > bestR) bestR = run, r = j;
    }
    return {bestL + bestR, l, r};
}

Result maxSubarray(const vector<int>& a, int lo, int hi) {
    if (lo == hi) return {a[lo], lo, lo};
    int mid = lo + (hi - lo) / 2;
    Result left = maxSubarray(a, lo, mid);
    Result right = maxSubarray(a, mid + 1, hi);
    Result cross = maxCrossing(a, lo, mid, hi);
    if (left.sum >= right.sum && left.sum >= cross.sum) return left;
    if (right.sum >= cross.sum) return right;
    return cross;
}

int main() {
    vector<int> a = {-2, 1, -3, 4, -1, 2, 1};
    Result r = maxSubarray(a, 0, (int)a.size() - 1);
    assert(r.sum == 6 && r.left == 3 && r.right == 6);  // [4,-1,2,1]
    assert(maxSubarray({-5, -2, -9}, 0, 2).sum == -2);  // all negative
    cout << "Max sum = " << r.sum << " (indices " << r.left << ".." << r.right << ")\n";
}
