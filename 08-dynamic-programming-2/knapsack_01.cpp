// Lecture 9: 0/1 knapsack - recursion, memoization, tabulation, reconstruction.
// dp[i][w] = best value using the first i items with capacity w.
#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int rec(const vector<int>& wt, const vector<int>& val, int i, int w) {
    if (!i || !w) return 0;
    int k = i - 1;                            // item i lives at index i-1
    int best = rec(wt, val, k, w);            // skip
    if (wt[k] <= w)                           // take, only if it fits
        best = max(best, val[k] + rec(wt, val, k, w - wt[k]));
    return best;
}

int solve(const vector<int>& wt, const vector<int>& val, int i, int w,
          vector<vector<int>>& memo) {
    if (!i || !w) return 0;
    int& best = memo[i][w];
    if (best != -1) return best;
    int k = i - 1;
    best = solve(wt, val, k, w, memo);
    if (wt[k] <= w) best = max(best, val[k] + solve(wt, val, k, w - wt[k], memo));
    return best;
}

vector<vector<int>> buildTable(const vector<int>& wt, const vector<int>& val, int W) {
    int n = wt.size();
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
    for (int i = 1; i <= n; ++i)
        for (int w = 1; w <= W; ++w) {
            int k = i - 1;
            dp[i][w] = dp[k][w];  // skip
            if (wt[k] <= w) dp[i][w] = max(dp[i][w], val[k] + dp[k][w - wt[k]]);
        }
    return dp;
}

// Walk the table backwards: a value that differs from the cell above => item taken.
vector<int> chosenItems(const vector<vector<int>>& dp, const vector<int>& wt, int W) {
    vector<int> chosen;
    for (int i = (int)wt.size(), w = W; i > 0; --i)
        if (dp[i][w] != dp[i - 1][w]) {
            chosen.push_back(i - 1);
            w -= wt[i - 1];
        }
    reverse(chosen.begin(), chosen.end());
    return chosen;
}

int main() {
    vector<int> wt = {2, 3, 4}, val = {3, 4, 5};  // A, B, C
    int W = 5, n = 3;

    auto dp = buildTable(wt, val, W);
    vector<vector<int>> memo(n + 1, vector<int>(W + 1, -1));
    assert(dp[n][W] == 7);
    assert(rec(wt, val, n, W) == 7);
    assert(solve(wt, val, n, W, memo) == 7);
    assert((chosenItems(dp, wt, W) == vector<int>{0, 1}));  // A and B

    // The case where greedy by ratio fails: B + C = 220, not A + B = 160
    assert(buildTable({10, 20, 30}, {60, 100, 120}, 50)[3][50] == 220);

    for (const auto& row : dp) {
        for (int x : row) cout << x << ' ';
        cout << '\n';
    }
    cout << "Selected:";
    for (int i : chosenItems(dp, wt, W)) cout << ' ' << char('A' + i);
    cout << '\n';
}
