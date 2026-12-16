#include <bits/stdc++.h>
using namespace std;

// Directions mapping
vector<pair<int, int>> directions = {
    {0, 0},   // Placeholder for index 0
    {-1, 0},  // UP
    {-1, 1},  // UPPER RIGHT
    {0, 1},   // RIGHT
    {1, 1},   // LOWER RIGHT
    {1, 0},   // DOWN
    {1, -1},  // LOWER LEFT
    {0, -1},  // LEFT
    {-1, -1}  // UPPER LEFT
};

bool isValidTransition(pair<int, int> from, pair<int, int> to) {
    if (from.first == to.first && from.second == to.second) return false;
    if (from.first == to.first && abs(from.second - to.second) == 1) return true;
    if (from.second == to.second && abs(from.first - to.first) == 1) return true;
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    string input;
    while (cin >> input && input != "#") {
        if (input.size() == 0) continue;

        int n = input.size();
        vector<int> dir(n);
        for (int i = 0; i < n; ++i) {
            dir[i] = input[i] - '0';
        }

        vector<vector<int>> dp(n, vector<int>(2, 1e9)); // dp[i][j]: min violations up to i-th step using j-th foot (0 for left, 1 for right)
        dp[0][0] = 0;
        dp[0][1] = 0;

        for (int i = 1; i < n; ++i) {
            pair<int, int> currentDir = directions[dir[i]];
            pair<int, int> prevDir = directions[dir[i-1]];

            // Try to move left foot
            if (isValidTransition(prevDir, currentDir)) {
                dp[i][0] = min(dp[i][0], dp[i-1][0]);
                dp[i][0] = min(dp[i][0], dp[i-1][1] + 1);
            } else {
                dp[i][0] = min(dp[i][0], dp[i-1][0] + 1);
                dp[i][0] = min(dp[i][0], dp[i-1][1] + 1);
            }

            // Try to move right foot
            if (isValidTransition(prevDir, currentDir)) {
                dp[i][1] = min(dp[i][1], dp[i-1][1]);
                dp[i][1] = min(dp[i][1], dp[i-1][0] + 1);
            } else {
                dp[i][1] = min(dp[i][1], dp[i-1][1] + 1);
                dp[i][1] = min(dp[i][1], dp[i-1][0] + 1);
            }
        }

        cout << min(dp[n-1][0], dp[n-1][1]) << "\n";
    }

    return 0;
}
