#include<iostream>

using namespace std;

const int MOD = 1000000007;

void add(long long& a, const long long& b) {
    a = (a + b) % MOD;
}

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
            for (int len = 0; len <= i; ++len) {
                add(dp[(i+1)%2][j][len], dp[i % 2][j][len]);
                if (dp[i%2][j][len]) {
                    add(dp[(i+1)%2][j^x][len+1], dp[i % 2][j][len]);
                }
                dp[i%2][j][len] = 0;
            }
        }
    }

    long long f = 1;
    for (int i = 1; i <= n; ++i) {
        f = (f * i) % MOD;
        add(ans, dp[n % 2][k][i] * f);
    }

    cout << ans << '\n';
    return 0;
}
