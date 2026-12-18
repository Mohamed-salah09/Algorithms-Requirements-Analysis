// Lecture 7: why "locally best" is not always globally best.
#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <vector>
using namespace std;

// Always take the largest coin that fits. Returns -1 if it gets stuck.
int greedyCoins(vector<int> coins, int amount) {
    sort(coins.rbegin(), coins.rend());
    int count = 0;
    for (int c : coins) {
        count += amount / c;
        amount %= c;
    }
    return amount == 0 ? count : -1;
}

// Correct answer with dynamic programming: O(amount * coins).
int optimalCoins(const vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, INT_MAX);
    dp[0] = 0;
    for (int a = 1; a <= amount; ++a)
        for (int c : coins)
            if (c <= a && dp[a - c] != INT_MAX) dp[a] = min(dp[a], dp[a - c] + 1);
    return dp[amount] == INT_MAX ? -1 : dp[amount];
}

int main() {
    vector<int> coins = {1, 3, 4};
    assert(greedyCoins(coins, 6) == 3);   // 4 + 1 + 1
    assert(optimalCoins(coins, 6) == 2);  // 3 + 3
    cout << "Amount 6, coins {1,3,4}: greedy = " << greedyCoins(coins, 6)
         << ", optimal = " << optimalCoins(coins, 6) << '\n';
}
