#include <iostream>

using namespace std;

const int MOD = 1000000007;

int main() {
    int n, t;
    cin >> n >> t;
    
    long long dp[2][256][101] = {0};
    dp[0][0][0] = 1;
    
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        for (int j = 0; j < 256; ++j) {
            for (int k = 0; k <= i; ++k) {
                dp[(i+1)%2][j][k] = (dp[i%2][j][k] + dp[(i+1)%2][j][k]) % MOD;
                if (dp[i%2][j][k]) {
                    dp[(i+1)%2][j^x][k+1] = (dp[(i+1)%2][j^x][k+1] + dp[i%2][j][k]) % MOD;
                }
            }
        }
    }
    
    long long ans = 0;
    long long f = 1;
    for (int i = 1; i <= n; ++i) {
        f = (f * i) % MOD;
        ans = (ans + dp[n%2][t][i] * f) % MOD;
    }
    
    cout << ans << '\n';
    return 0;
}
