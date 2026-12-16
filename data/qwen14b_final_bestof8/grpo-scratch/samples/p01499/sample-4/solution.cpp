#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N, T;
    cin >> N >> T;
    vector<int> difficulties(N);
    for (int i = 0; i < N; ++i) {
        cin >> difficulties[i];
    }

    // Sort difficulties to handle the problem as a permutation problem
    sort(difficulties.begin(), difficulties.end());

    vector<vector<int>> dp(N, vector<int>(T + 1, 0));
    dp[0][0] = 1;

    for (int i = 1; i < N; ++i) {
        dp[i][0] = dp[i - 1][0];
        for (int j = 1; j <= T; ++j) {
            dp[i][j] = dp[i - 1][j];
            if (difficulties[i] > difficulties[i - 1]) {
                dp[i][j] = (dp[i][j] + dp[i - 1][j - 1]) % MOD;
            }
        }
    }

    int result = 0;
    for (int j = 0; j <= T; ++j) {
        result = (result + dp[N - 1][j]) % MOD;
    }

    cout << result << endl;
    return 0;
}
