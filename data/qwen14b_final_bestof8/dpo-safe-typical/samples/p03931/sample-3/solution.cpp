#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1000000007;

inline void add(long long& a, const long long& b) {
    a += b;
    if (a >= MOD) a -= MOD;
}

int main() {
    int n, t, x;
    cin >> n >> t;
    vector<vector<long long>> dp(2, vector<long long>(256));
    dp[0][0] = 1;
    
    for (int i = 0; i < n; ++i) {
        cin >> x;
        for (int j = 0; j < 256; ++j) {
            dp[(i+1)%2][j] = dp[i%2][j];
            if (dp[i%2][j]) {
                dp[(i+1)%2][j^x]++;
                if (dp[(i+1)%2][j^x] >= MOD) dp[(i+1)%2][j^x] -= MOD;
            }
        }
    }
    
    long long ans = 0;
    long long f = 1;
    for (int i = 1; i <= n; ++i) {
        f = f * i % MOD;
        add(ans, dp[n%2][t] * f);
    }
    
    cout << ans << '\n';
    return 0;
}
