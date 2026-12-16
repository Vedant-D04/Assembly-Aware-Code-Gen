#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    string s;
    while (cin >> s && s != "#") {
        int n = s.size();
        vector<int> dp(n, INT_MAX);

        // Possible transitions based on foot positions
        // 0: left foot, 1: right foot
        vector<vector<int>> transitions = {
            {1, 0}, // 0 -> 1 or 1 -> 0
            {0, 1}  // 1 -> 0 or 0 -> 1
        };

        // Initialize base cases
        dp[0] = 0; // No violation for the first step

        for (int i = 1; i < n; ++i) {
            int current_dir = s[i] - '1';
            for (int j = 0; j < 2; ++j) { // j = 0: left foot, j = 1: right foot
                for (int k = 0; k < 2; ++k) { // k = 0: left foot, k = 1: right foot
                    int prev_dir = s[i-1] - '1';
                    int cost = (j == k); // Cost is 1 if both feet use the same direction
                    dp[i] = min(dp[i], dp[i-1] + cost);
                }
            }
        }

        cout << dp[n-1] << "\n";
    }

    return 0;
}
