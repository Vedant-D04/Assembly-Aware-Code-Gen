#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1000000007;

inline void add(long long &a, const long long &b) {
    a = (a + b) % MOD;
}

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (auto &x : a) cin >> x;

    // dp[i][j] will store the number of ways to form a subset of size i with XOR j
    vector<vector<long long>> dp(n + 1, vector<long long>(256));
    dp[0][0] = 1;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j <= n; ++j) {
            for (int val = 0; val < 256; ++val) {
                if (dp[j][val]) {
                    add(dp[j + 1][val ^ a[i]], dp[j][val]);
                }
            }
        }
    }

    long long ans = 0;
    long long fact = 1;
    for (int i = 1; i <= n; ++i) {
        fact = (fact * i) % MOD;
        if (dp[i][k]) {
            add(ans, (dp[i][k] * fact) % MOD);
        }
    }

    cout << ans << '\n';
    return 0;
}
