// Lecture 8: climbing stairs (1 or 2 steps), plus the 1/2/3 practice version.
// ways[i] = number of move sequences that land exactly on step i.
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;
using ll = long long;

ll waysRecursive(int n) {  // exponential
    if (n <= 1) return 1;
    return waysRecursive(n - 1) + waysRecursive(n - 2);
}

ll solve(int n, vector<ll>& memo) {
    if (n <= 1) return 1;
    if (memo[n] != -1) return memo[n];
    ll left = solve(n - 1, memo);
    return memo[n] = left + solve(n - 2, memo);
}

ll waysMemo(int n) {
    vector<ll> memo(n + 1, -1);
    return solve(n, memo);
}

ll waysTable(int n) {
    if (n <= 1) return 1;
    vector<ll> ways(n + 1);
    ways[0] = ways[1] = 1;
    for (int i = 2; i <= n; ++i) ways[i] = ways[i - 1] + ways[i - 2];
    return ways[n];
}

ll waysOptimized(int n) {  // keep only the two counts we need
    ll prev2 = 1, prev1 = 1;
    for (int i = 2; i <= n; ++i) {
        ll current = prev1 + prev2;
        prev2 = prev1;
        prev1 = current;
    }
    return prev1;
}

ll waysThreeSteps(int n) {  // last move is 1, 2 or 3
    vector<ll> w(n + 1, 0);
    w[0] = 1;
    for (int i = 1; i <= n; ++i)
        for (int step = 1; step <= 3 && step <= i; ++step) w[i] += w[i - step];
    return w[n];
}

int main() {
    assert(waysTable(3) == 3);
    assert(waysTable(5) == 8);
    assert(waysTable(6) == 13);
    for (int n = 0; n <= 20; ++n) {
        assert(waysMemo(n) == waysRecursive(n));
        assert(waysTable(n) == waysRecursive(n));
        assert(waysOptimized(n) == waysRecursive(n));
    }
    assert(waysThreeSteps(4) == 7);
    cout << "ways(5) = " << waysTable(5) << ", ways(6) = " << waysTable(6) << '\n';
}
