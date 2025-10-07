#include <bits/stdc++.h>
using namespace std;

#define int long long
#define vi vector<int>
#define pii pair<int, int>
#define all(x) (x).begin(), (x).end()

const int INF = 1e18;

int knapsack(int n, int W, vi &weights, vi &values) {
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
    
    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i - 1][w];
            if (w >= weights[i - 1]) {
                dp[i][w] = max(dp[i][w], dp[i - 1][w - weights[i - 1]] + values[i - 1]);
            }
        }
    }
    
    return dp[n][W];
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, W;
    cin >> n >> W;
    vi weights(n), values(n);

    for (int i = 0; i < n; i++) {
        cin >> weights[i] >> values[i];
    }

    cout << knapsack(n, W, weights, values) << "\n";

    return 0;
}

/*
Input:
4 8
2 3
3 4
4 5
5 6

Output:
10
*/

// Let me know if you want an optimized version or need me to add input/output redirection for your Sublime setup! 🚀
