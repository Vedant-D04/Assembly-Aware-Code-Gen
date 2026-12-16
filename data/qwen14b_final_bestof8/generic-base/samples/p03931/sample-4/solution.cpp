#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // dp[mask] will store the number of ways to get XOR k using elements represented by mask
    vector<int> dp(1 << n, 0);
    dp[0] = 1; // There's one way to have XOR 0 with an empty subset

    for (int i = 0; i < n; ++i) {
        for (int mask = (1 << n) - 1; mask >= 0; --mask) {
            dp[mask | (1 << i)] = (dp[mask | (1 << i)] + dp[mask]) % MOD;
        }
    }

    cout << dp[(1 << n) - 1] - dp[(1 << n) - 1 ^ k] << endl;
    return 0;
}
