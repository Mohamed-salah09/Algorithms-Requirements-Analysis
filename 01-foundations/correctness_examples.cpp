// Lecture 1: loop invariants and counterexamples.
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;

// Invariant: at the start of iteration i, t is not in a[0..i-1].
int linearSearch(const vector<int>& a, int t) {
    for (int i = 0; i < (int)a.size(); ++i)
        if (a[i] == t) return i;  // first occurrence
    return -1;                    // i == n: t is not in a[0..n-1]
}

// Invariant: at the start of iteration i, a[0..i-1] holds the first i
// original elements, sorted.
void insertionSort(vector<int>& a) {
    for (int i = 1; i < (int)a.size(); ++i) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {  // shift bigger elements right
            a[j + 1] = a[j];
            --j;
        }
        a[j + 1] = key;
    }
}

// Invariant: at the start of iteration i, best is the largest of a[0..i-1].
// Precondition: a is not empty.
int maximum(const vector<int>& a) {
    int best = a[0];
    for (size_t i = 1; i < a.size(); ++i)
        if (a[i] > best) best = a[i];
    return best;
}

// WRONG on purpose: "sort, then a[0] == a[n-1] means duplicate".
// Input is assumed already sorted.
bool flawedDuplicateCheck(const vector<int>& sorted) {
    return sorted.front() == sorted.back();
}

// "Second largest" as the second DISTINCT value.
// Returns false if all values are equal.
bool secondDistinct(const vector<int>& a, int& out) {
    int m = maximum(a);
    bool found = false;
    for (int x : a)
        if (x != m && (!found || x > out)) {
            out = x;
            found = true;
        }
    return found;
}

// "Second largest" counting repetitions. Precondition: a.size() >= 2.
int secondWithRepetition(vector<int> a) {
    insertionSort(a);
    return a[a.size() - 2];
}

int main() {
    vector<int> a = {5, 2, 9, 1, 5};
    assert(linearSearch(a, 9) == 2);
    assert(linearSearch(a, 5) == 0);
    assert(linearSearch(a, 7) == -1);
    assert(maximum(a) == 9);
    assert(maximum({-4, -2, -8}) == -2);

    insertionSort(a);
    assert((a == vector<int>{1, 2, 5, 5, 9}));

    // Counterexample: there IS a duplicate (2), but the flawed check says no.
    assert(!flawedDuplicateCheck({1, 2, 2, 3, 4}));

    // The two definitions of "second largest" disagree on [5,5,3].
    int s = 0;
    assert(secondDistinct({5, 5, 3}, s) && s == 3);
    assert(secondWithRepetition({5, 5, 3}) == 5);

    cout << "All invariant and counterexample checks passed\n";
}
