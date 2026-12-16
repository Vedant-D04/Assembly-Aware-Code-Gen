#include <iostream>
using namespace std;

const int MOD = 1000000007;

void add(long long& a, long long b) {
    a = (a + b) % MOD;
}

int main() {
    int n, k;
    cin >> n >> k;
    long long ans = 0;
    long long dp[2][256][101] = {0};
    dp[0][0][0] = 1;

    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        for (int j = 0; j < 256; ++j) {
            for (int m = 0; m <= i; ++m) {
                dp[(i+1)%2][j][m] = dp[i%2][j][m];
                if (dp[i%2][j][m]) {
                    dp[(i+1)%2][j^x][m+1] = (dp[(i+1)%2][j^x][m+1] + dp[i%2][j][m]) % MOD;
                }
            }
        }
        for (int j = 0; j < 256; ++j) {
            for (int m = 0; m <= i; ++m) {
                dp[i%2][j][m] = 0;
            }
        }
    }

    long long fact = 1;
    for (int i = 1; i <= n; ++i) {
        fact = (fact * i) % MOD;
        if (dp[n%2][k][i]) {
            ans = (ans + dp[n%2][k][i] * fact) % MOD;
        }
    }

    cout << ans << '\n';
    return 0;
}
