#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector<ll> dp(1 << 8, 0);
    dp[0] = 1;

    for (int i = 0; i < n; ++i) {
        for (int mask = (1 << 8) - 1; mask >= 0; --mask) {
            if (dp[mask] > 0) {
                dp[mask ^ a[i]] = (dp[mask ^ a[i]] + dp[mask]) % MOD;
            }
        }
    }

    cout << dp[k] << '\n';

    return 0;
}
