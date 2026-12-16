#include <iostream>
using namespace std;

const int MOD = 1000000007;

void add(long long &a, const long long &b) {
    a = (a + b) % MOD;
}

int main() {
    int n, k, x;
    cin >> n >> k;
    long long ans = 0;
    long long dp[2][256][101] = {};
    dp[0][0][0] = 1;

    for (int i = 0; i < n; ++i) {
        cin >> x;
        for (int j = 0; j < 256; ++j) {
            for (int l = 0; l <= i; ++l) {
                if (dp[i % 2][j][l]) {
                    add(dp[(i + 1) % 2][j ^ x][l + 1], dp[i % 2][j][l]);
                }
            }
        }
        // Clear the current slice to avoid redundant calculations
        memset(dp[i % 2], 0, sizeof(dp[i % 2]));
    }

    long long fact = 1;
    for (int i = 1; i <= n; ++i) {
        fact = (fact * i) % MOD;
        if (dp[n % 2][k][i]) {
            add(ans, dp[n % 2][k][i] * fact);
        }
    }
    cout << ans << '\n';
    return 0;
}
