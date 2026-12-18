// Subset Sum: is there a subset of the numbers that adds up to exactly T?
// NP-complete, yet the DP below runs in O(n*T). That is "pseudo-polynomial":
// polynomial in the VALUE of T, but exponential in the number of bits needed to write T.
#include <cassert>
#include <iostream>
#include <random>
#include <vector>
using namespace std;

// Certificate = indices of chosen numbers. Verification is polynomial.
bool verify(const vector<int>& a, const vector<int>& cert, int target) {
    vector<bool> used(a.size(), false);
    long long sum = 0;
    for (int i : cert) {
        if (i < 0 || i >= (int)a.size() || used[i]) return false;
        used[i] = true;
        sum += a[i];
    }
    return sum == target;
}

bool bruteForce(const vector<int>& a, int target) {  // O(2^n * n)
    int n = a.size();
    for (int mask = 0; mask < (1 << n); ++mask) {
        long long sum = 0;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) sum += a[i];
        if (sum == target) return true;
    }
    return false;
}

// dp[i][s] = can the first i numbers make sum s?  Same shape as 0/1 knapsack.
bool dpSolve(const vector<int>& a, int target, vector<int>* cert = nullptr) {
    int n = a.size();
    vector<vector<bool>> dp(n + 1, vector<bool>(target + 1, false));
    dp[0][0] = true;
    for (int i = 1; i <= n; ++i)
        for (int s = 0; s <= target; ++s)
            dp[i][s] = dp[i - 1][s] || (s >= a[i - 1] && dp[i - 1][s - a[i - 1]]);
    if (!dp[n][target]) return false;
    if (cert)
        for (int i = n, s = target; i > 0; --i)
            if (!dp[i - 1][s]) {  // item i-1 was needed
                cert->push_back(i - 1);
                s -= a[i - 1];
            }
    return true;
}

int main() {
    vector<int> a = {3, 34, 4, 12, 5, 2};
    vector<int> cert;
    assert(dpSolve(a, 9, &cert) && verify(a, cert, 9));  // 4 + 5, or 3 + 4 + 2
    assert(!dpSolve(a, 30) && !bruteForce(a, 30));

    mt19937 rng(5);
    for (int t = 0; t < 1000; ++t) {
        int n = 1 + rng() % 8;
        vector<int> v(n);
        for (int& x : v) x = 1 + rng() % 15;
        int target = rng() % 40;
        vector<int> c;
        bool dp = dpSolve(v, target, &c);
        assert(dp == bruteForce(v, target));
        if (dp) assert(verify(v, c, target));
    }
    cout << "Subset sum: DP, brute force and verifier agree on 1000 random cases\n";
}
