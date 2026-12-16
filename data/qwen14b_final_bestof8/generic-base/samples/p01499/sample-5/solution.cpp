#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, T;
    cin >> N >> T;

    vector<int> D(N);
    for (int &d : D) cin >> d;

    vector<vector<int>> dp(N, vector<int>(T + 1));
    dp[0][0] = 1;

    for (int i = 1; i < N; ++i) {
        dp[i][0] = dp[i - 1][0];
        if (D[i] > D[i - 1]) {
            for (int j = 1; j <= T; ++j) {
                dp[i][j] = dp[i - 1][j - 1];
            }
        } else {
            for (int j = 1; j <= T; ++j) {
                dp[i][j] = (dp[i - 1][j] + dp[i - 1][j - 1]) % MOD;
            }
        }
        for (int j = 0; j < T; ++j) {
            dp[i][j + 1] = (dp[i][j + 1] + dp[i][j]) % MOD;
        }
    }

    int result = 0;
    for (int j = 0; j <= T; ++j) {
        result = (result + dp[N - 1][j]) % MOD;
    }

    cout << result << '\n';

    return 0;
}
