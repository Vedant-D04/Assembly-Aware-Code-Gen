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

    vector<vector<int>> dp(N + 1, vector<int>(T + 1));
    dp[0][0] = 1;

    for (int i = 1; i <= N; ++i) {
        for (int j = 0; j <= T; ++j) {
            dp[i][j] = dp[i - 1][j];
            if (j > 0) {
                dp[i][j] = (dp[i][j] + dp[i - 1][j - 1]) % MOD;
            }
            for (int k = 0; k < i && D[k] <= D[i - 1]; ++k) {
                dp[i][j] = (dp[i][j] + dp[k][j]) % MOD;
            }
        }
    }

    int result = 0;
    for (int j = 0; j <= T; ++j) {
        result = (result + dp[N][j]) % MOD;
    }

    cout << result << '\n';

    return 0;
}
