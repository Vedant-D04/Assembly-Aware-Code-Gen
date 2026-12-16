#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for(auto &x: a) cin >> x;
    vector<vector<int>> dp(1 << n, vector<int>(256, 0));
    dp[0][0] = 1;
    for(int mask = 0; mask < (1 << n); ++mask) {
        for(int i = 0; i < n; ++i) {
            if(mask & (1 << i)) {
                int prev_xor = mask ^ (1 << i);
                dp[mask][a[i]] += dp[prev_xor][k ^ a[i]];
                dp[mask][a[i]] %= MOD;
            }
        }
    }
    long long ans = 0;
    for(int mask = 1; mask < (1 << n); ++mask) {
        if(dp[mask][k]) {
            ans += dp[mask][k];
            ans %= MOD;
        }
    }
    cout << ans << "\n";
}
