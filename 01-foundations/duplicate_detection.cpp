// Lecture 1: one problem, four solutions.
// Is there any duplicate student ID in the array?
#include <algorithm>
#include <cassert>
#include <iostream>
#include <unordered_set>
#include <vector>
using namespace std;

// Engineer A: compare every pair. Time Theta(n^2), extra space O(1).
bool bruteForce(const vector<int>& a) {
    for (size_t i = 0; i < a.size(); ++i)
        for (size_t j = i + 1; j < a.size(); ++j)
            if (a[i] == a[j]) return true;
    return false;
}

// Engineer B: sort, then duplicates must be neighbours. Time Theta(n log n).
// The array is taken by value, so the caller's data is not modified (O(n) copy).
bool sortAndScan(vector<int> a) {
    sort(a.begin(), a.end());
    for (size_t i = 1; i < a.size(); ++i)
        if (a[i - 1] == a[i]) return true;
    return false;
}

// Engineer C: remember what we have seen. Expected O(n), worst O(n^2), space O(n).
bool hashSet(const vector<int>& a) {
    unordered_set<int> seen;
    for (int x : a)
        if (!seen.insert(x).second) return true;  // .second == false: already there
    return false;
}

// Engineer D: one bit per possible value. Requires values in [1, maxValue].
// Time O(n + maxValue), space maxValue bits (10^6 bits = 125 KB).
bool bitVector(const vector<int>& a, int maxValue) {
    vector<bool> seen(maxValue + 1, false);
    for (int x : a) {
        assert(x >= 1 && x <= maxValue);  // the assumption this solution needs
        if (seen[x]) return true;
        seen[x] = true;
    }
    return false;
}

int main() {
    vector<int> withDup = {3, 7, 1, 7, 4};  // the lecture example
    vector<int> unique = {3, 7, 1, 9, 4};

    for (const auto& a : {withDup, unique}) {
        bool expected = bruteForce(a);
        assert(sortAndScan(a) == expected);
        assert(hashSet(a) == expected);
        assert(bitVector(a, 10) == expected);
    }
    assert(bruteForce(withDup));
    assert(!bruteForce(unique));

    cout << boolalpha;
    cout << "[3,7,1,7,4] has duplicate: " << hashSet(withDup) << '\n';
    cout << "[3,7,1,9,4] has duplicate: " << hashSet(unique) << '\n';
}
