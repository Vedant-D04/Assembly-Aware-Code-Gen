#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, T;
    cin >> N >> T;
    vector<int> D(N);
    for (auto &d : D) cin >> d;

    vector<long long> dp(N, 0);
    dp[0] = 1;

    for (int i = 1; i < N; ++i) {
        long long sum = 0;
        for (int j = 0; j <= T; ++j) {
            if (i - j >= 0 && D[i - j] <= D[i]) {
                sum = (sum + dp[i - j]) % MOD;
            }
        }
        dp[i] = sum;
    }

    cout << dp[N - 1] << '\n';

    return 0;
}
