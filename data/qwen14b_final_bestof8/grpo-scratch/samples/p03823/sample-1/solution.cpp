#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    long long N, A, B;
    cin >> N >> A >> B;
    vector<long long> S(N);
    for (int i = 0; i < N; ++i) {
        cin >> S[i];
    }

    // To ensure the constraints, we need to check if it's possible to partition
    // the array into two subsets with the given differences.
    vector<long long> dp(N + 1, 0);
    dp[0] = 1;

    for (int i = 0; i < N; ++i) {
        vector<long long> new_dp(N + 1, 0);
        for (int j = 0; j <= N; ++j) {
            if (dp[j] == 0) continue;
            if (j < N && S[i] - S[j] >= A) {
                new_dp[j + 1] = (new_dp[j + 1] + dp[j]) % MOD;
            }
            if (j > 0 && S[i] - S[j - 1] >= B) {
                new_dp[j - 1] = (new_dp[j - 1] + dp[j]) % MOD;
            }
        }
        dp = move(new_dp);
    }

    long long result = 0;
    for (int j = 0; j <= N; ++j) {
        result = (result + dp[j]) % MOD;
    }

    cout << result << "\n";

    return 0;
}
