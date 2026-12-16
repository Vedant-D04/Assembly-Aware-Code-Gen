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
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> h(N);
    for (int &x : h) cin >> x;

    vector<ll> dp(101, 0);
    dp[0] = 1;

    for (int i = 0; i < N; ++i) {
        vector<ll> new_dp(101, 0);
        for (int j = 0; j <= h[i]; ++j) {
            for (int k = 0; k <= h[i]; ++k) {
                if (j > 0 && k > 0) {
                    new_dp[j] = (new_dp[j] + dp[k - 1]) % MOD;
                } else if (j == 0 && k == 0) {
                    new_dp[j] = (new_dp[j] + dp[k]) % MOD;
                }
            }
        }
        dp = move(new_dp);
    }

    ll result = 0;
    for (int i = 1; i <= 100; ++i) {
        result = (result + dp[i]) % MOD;
    }

    cout << result << "\n";
    return 0;
}
