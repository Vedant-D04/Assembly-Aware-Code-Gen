#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> h(N);
    for (int i = 0; i < N; ++i) {
        cin >> h[i];
    }

    vector<int> dp(101, 0);
    dp[0] = 1;

    for (int i = 0; i < N - 1; ++i) {
        vector<int> new_dp(101, 0);
        for (int j = 0; j <= min(h[i], h[i + 1]); ++j) {
            if (j > 0) {
                new_dp[j] = (new_dp[j] + dp[j - 1]) % MOD;
            }
            if (j < h[i]) {
                new_dp[j] = (new_dp[j] + dp[j]) % MOD;
            }
        }
        dp = move(new_dp);
    }

    int result = 0;
    for (int j = 0; j <= h[N - 1]; ++j) {
        result = (result + dp[j]) % MOD;
    }

    cout << result << '\n';
    return 0;
}
