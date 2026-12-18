// Lecture 8: Fibonacci four ways.
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;
using ll = long long;  // exact up to n = 92

// 1) Plain recursion: exponential time, O(n) stack.
ll fibRecursive(int n, int& calls) {
    ++calls;
    if (n <= 1) return n;
    ll left = fibRecursive(n - 1, calls);
    return left + fibRecursive(n - 2, calls);
}

// 2) Memoization (top-down): O(n) time, O(n) space.
ll fibMemo(int n, vector<ll>& memo) {
    if (n <= 1) return n;
    if (memo[n] != -1) return memo[n];  // cache hit
    ll left = fibMemo(n - 1, memo);
    return memo[n] = left + fibMemo(n - 2, memo);
}

// 3) Tabulation (bottom-up): O(n) time, O(n) space.
ll fibTable(int n) {
    if (n <= 1) return n;  // also avoids writing dp[1] when n == 0
    vector<ll> dp(n + 1);
    dp[0] = 0;
    dp[1] = 1;
    for (int i = 2; i <= n; ++i) dp[i] = dp[i - 1] + dp[i - 2];
    return dp[n];
}

// 4) Space optimized: O(n) time, O(1) space.
ll fibOptimized(int n) {
    if (n <= 1) return n;
    ll prev2 = 0, prev1 = 1;
    for (int i = 2; i <= n; ++i) {
        ll current = prev1 + prev2;
        prev2 = prev1;
        prev1 = current;
    }
    return prev1;
}

int main() {
    int calls = 0;
    assert(fibRecursive(5, calls) == 5);
    assert(calls == 15);  // 15 calls for only 6 distinct subproblems

    for (int n = 0; n <= 20; ++n) {
        int c = 0;
        vector<ll> memo(n + 1, -1);
        ll expected = fibRecursive(n, c);
        assert(fibMemo(n, memo) == expected);
        assert(fibTable(n) == expected);
        assert(fibOptimized(n) == expected);
    }
    cout << "fib(5) = " << fibTable(5) << " (recursive calls: " << calls << ")\n";
    cout << "fib(90) = " << fibOptimized(90) << '\n';
}
