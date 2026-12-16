#include <iostream>
#include <algorithm>

using namespace std;

const int MOD = 1000000007;

int main() {
    int n, k;
    cin >> n >> k;
    long long ans = 0;
    long long dp[2][256][101] = {};
    dp[0][0][0] = 1;

    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        for (int j = 0; j < 256; ++j) {
            for (int k = 0; k <= i; ++k) {
                dp[(i + 1) % 2][j][k] += dp[i % 2][j][k];
                dp[(i + 1) % 2][j][k] %= MOD;
                if (dp[i % 2][j][k]) {
                    dp[(i + 1) % 2][j ^ x][k + 1] += dp[i % 2][j][k];
                    dp[(i + 1) % 2][j ^ x][k + 1] %= MOD;
                }
                dp[i % 2][j][k] = 0;
            }
        }
    }

    long long fact = 1;
    for (int i = 1; i <= n; ++i) {
        fact = (fact * i) % MOD;
        if (dp[n % 2][k][i]) {
            ans += (dp[n % 2][k][i] * fact) % MOD;
            ans %= MOD;
        }
    }

    cout << ans << '\n';
    return 0;
}
