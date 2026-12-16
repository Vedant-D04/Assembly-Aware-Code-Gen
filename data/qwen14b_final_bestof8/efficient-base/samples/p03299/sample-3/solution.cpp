#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> h(N);
    for (int &x : h) cin >> x;

    vector<vector<int>> dp(N + 1, vector<int>(2, 0));
    dp[0][0] = 1;

    for (int i = 1; i <= N; ++i) {
        vector<vector<int>> new_dp(i + 1, vector<int>(2, 0));
        for (int j = 0; j <= i - 1; ++j) {
            if (h[j] > h[i - 1]) continue;
            for (int k = 0; k <= 1; ++k) {
                int cnt = dp[j][k];
                if (cnt == 0) continue;
                int new_k = (k + h[j] % 2) % 2;
                new_dp[i][new_k] = (new_dp[i][new_k] + cnt) % MOD;
            }
        }
        dp = move(new_dp);
    }

    int result = 0;
    for (int k = 0; k <= 1; ++k) {
        result = (result + dp[N][k]) % MOD;
    }

    cout << result << '\n';
    return 0;
}
