#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (auto &x : a) cin >> x;

    vector<int> dp(1 << n);
    dp[0] = 1;
    for (int mask = 0; mask < (1 << n); ++mask) {
        int xor_sum = 0;
        int cnt = 0;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                xor_sum ^= a[i];
                ++cnt;
            }
        }
        if (xor_sum == k) {
            for (int i = 0; i < n; ++i) {
                if (mask & (1 << i)) {
                    int new_mask = mask ^ (1 << i);
                    dp[mask] = (dp[mask] + dp[new_mask]) % MOD;
                }
            }
        }
    }

    int ans = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (__builtin_popcount(mask) > 0 && __builtin_popcount(mask) <= n) {
            ans = (ans + dp[mask]) % MOD;
        }
    }

    cout << ans << '\n';
}
