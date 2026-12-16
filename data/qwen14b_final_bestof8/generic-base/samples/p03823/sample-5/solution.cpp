#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    long long N, A, B;
    cin >> N >> A >> B;

    vector<long long> S(N);
    for (auto &s : S) cin >> s;

    vector<vector<int>> dp(N + 1, vector<int>(2, 0));
    dp[0][0] = 1; // Base case: empty set

    for (int i = 0; i < N; ++i) {
        for (int j = N; j >= 0; --j) {
            if (j > 0 && S[i] - S[j - 1] >= A) {
                dp[j][0] = (dp[j][0] + dp[j - 1][0]) % MOD;
            }
            if (j > 0 && S[i] - S[j - 1] >= B) {
                dp[j][1] = (dp[j][1] + dp[j - 1][1]) % MOD;
            }
        }
        for (int j = 0; j <= N; ++j) {
            dp[j][0] = (dp[j][0] + dp[j][1]) % MOD;
        }
        fill(dp[N].begin(), dp[N].end(), 0); // Reset for next iteration
    }

    int result = 0;
    for (int i = 0; i <= N; ++i) {
        result = (result + dp[i][0]) % MOD;
    }

    cout << result << "\n";
    return 0;
}
