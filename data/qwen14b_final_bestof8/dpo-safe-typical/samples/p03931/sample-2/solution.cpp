#include <iostream>
using namespace std;

const int MOD = 1000000007;

inline void add(int &a, int b) {
    a = (a + b) % MOD;
}

int main() {
    int n, k;
    cin >> n >> k;
    int a[101];
    for (int i = 0; i < n; ++i) cin >> a[i];

    int dp[2][256][101] = {};
    dp[0][0][0] = 1;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 256; ++j) {
            for (int l = 0; l <= i; ++l) {
                if (dp[i % 2][j][l]) {
                    dp[(i + 1) % 2][j ^ a[i]][l + 1] += dp[i % 2][j][l];
                    dp[(i + 1) % 2][j ^ a[i]][l + 1] %= MOD;
                }
            }
        }
    }

    long long ans = 0;
    long long fact = 1;
    for (int i = 1; i <= n; ++i) {
        fact = fact * i % MOD;
        if (dp[n % 2][k][i]) {
            ans = (ans + (long long)dp[n % 2][k][i] * fact) % MOD;
        }
    }
    cout << ans << endl;
    return 0;
}
