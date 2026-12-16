#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

ll modpow(ll base, ll exp, ll mod) {
    ll res = 1;
    while (exp > 0) {
        if (exp & 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<ll> h(n);
    for (int i = 0; i < n; ++i) cin >> h[i];

    vector<vector<ll>> dp(n, vector<ll>(100, 0));
    dp[0][0] = 1;

    for (int i = 0; i < n - 1; ++i) {
        vector<vector<ll>> ndp(n, vector<ll>(100, 0));
        for (int j = 0; j < 100; ++j) {
            if (dp[i][j] == 0) continue;
            for (int k = 0; k < 100; ++k) {
                if (j + k >= min(h[i], h[i + 1]) - 1) break;
                if ((j + k) % 2 == 0) {
                    ndp[i + 1][(j + k) / 2] = (ndp[i + 1][(j + k) / 2] + dp[i][j]) % MOD;
                } else {
                    ndp[i + 1][(j + k) / 2 + 1] = (ndp[i + 1][(j + k) / 2 + 1] + dp[i][j]) % MOD;
                }
            }
        }
        dp = move(ndp);
    }

    ll ans = 0;
    for (int j = 0; j < 100; ++j) {
        ans = (ans + dp[n - 1][j]) % MOD;
    }

    cout << ans << '\n';
    return 0;
}
