// Lecture 9: Longest Common Subsequence.
// dp[i][j] = LCS length of the first i chars of X and first j chars of Y.
#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int rec(const string& X, const string& Y, int i, int j) {
    if (!i || !j) return 0;
    if (X[i - 1] == Y[j - 1]) return 1 + rec(X, Y, i - 1, j - 1);
    return max(rec(X, Y, i - 1, j), rec(X, Y, i, j - 1));
}

int solve(const string& X, const string& Y, int i, int j, vector<vector<int>>& memo) {
    if (!i || !j) return 0;
    int& v = memo[i][j];
    if (v != -1) return v;
    return v = X[i - 1] == Y[j - 1]
                   ? 1 + solve(X, Y, i - 1, j - 1, memo)
                   : max(solve(X, Y, i - 1, j, memo), solve(X, Y, i, j - 1, memo));
}

vector<vector<int>> buildTable(const string& X, const string& Y) {
    int m = X.size(), n = Y.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= m; ++i)
        for (int j = 1; j <= n; ++j)
            if (X[i - 1] == Y[j - 1])
                dp[i][j] = 1 + dp[i - 1][j - 1];             // match: diagonal
            else
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);  // up or left
    return dp;
}

string reconstruct(const string& X, const string& Y, const vector<vector<int>>& dp) {
    string lcs;
    int i = X.size(), j = Y.size();
    while (i > 0 && j > 0) {
        if (X[i - 1] == Y[j - 1]) {
            lcs += X[i - 1];
            --i;
            --j;
        } else if (dp[i - 1][j] > dp[i][j - 1]) {
            --i;
        } else {
            --j;  // move left on a tie
        }
    }
    reverse(lcs.begin(), lcs.end());
    return lcs;
}

int main() {
    string X = "ABCD", Y = "ACBD";
    int m = X.size(), n = Y.size();
    auto dp = buildTable(X, Y);
    vector<vector<int>> memo(m + 1, vector<int>(n + 1, -1));
    assert(dp[m][n] == 3);
    assert(rec(X, Y, m, n) == 3);
    assert(solve(X, Y, m, n, memo) == 3);
    assert(reconstruct(X, Y, dp) == "ACD");  // "ABD" is also valid

    cout << "LCS length: " << dp[m][n] << "\nLCS: " << reconstruct(X, Y, dp) << '\n';
}
