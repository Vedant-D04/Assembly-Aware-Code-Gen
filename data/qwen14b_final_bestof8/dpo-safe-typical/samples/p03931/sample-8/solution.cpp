#include <iostream>
using namespace std;

const int MOD = 1000000007;

void add(long long &a, const long long &b) {
    a += b;
    if (a >= MOD) a -= MOD;
}

int main() {
    int n, k;
    cin >> n >> k;
    long long dp[2][256][101] = {};
    dp[0][0][0] = 1;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        for (int j = 0; j < 256; ++j) {
            for (int len = 0; len <= i; ++len) {
                dp[(i+1)%2][j][len] = dp[i%2][j][len];
                if (dp[i%2][j][len]) {
                    add(dp[(i+1)%2][j^x][len+1], dp[i%2][j][len]);
                }
            }
        }
    }
    long long ans = 0;
    long long fact = 1;
    for (int len = 1; len <= n; ++len) {
        fact = (fact * len) % MOD;
        add(ans, dp[n%2][k][len] * fact % MOD);
    }
    cout << ans << '\n';
    return 0;
}
