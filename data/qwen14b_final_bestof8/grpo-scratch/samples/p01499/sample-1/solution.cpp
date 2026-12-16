#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, T;
    cin >> N >> T;

    vector<int> difficulties(N);
    for (int i = 0; i < N; ++i) {
        cin >> difficulties[i];
    }

    vector<vector<int>> dp(N + 1, vector<int>(T + 1, 0));
    dp[0][0] = 1;

    for (int i = 1; i <= N; ++i) {
        for (int j = 0; j <= T; ++j) {
            dp[i][j] = dp[i - 1][j];
            if (j > 0) {
                dp[i][j] = (dp[i][j] + dp[i - 1][j - 1]) % MOD;
            }
            if (i > 1 && difficulties[i - 1] >= difficulties[i - 2]) {
                dp[i][j] = (dp[i][j] + dp[i - 1][T]) % MOD;
            }
        }
    }

    int result = 0;
    for (int j = 0; j <= T; ++j) {
        result = (result + dp[N][j]) % MOD;
    }

    cout << result << "\n";

    return 0;
}
