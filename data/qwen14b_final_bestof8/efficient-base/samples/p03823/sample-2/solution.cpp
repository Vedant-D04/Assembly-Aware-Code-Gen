#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

ll power(ll x, ll y) {
    if (y == 0) return 1;
    ll p = power(x, y / 2) % MOD;
    p = (p * p) % MOD;
    return y % 2 ? (p * x) % MOD : p;
}

ll modInverse(ll a) {
    return power(a, MOD - 2);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll N, A, B;
    cin >> N >> A >> B;
    vector<ll> S(N);
    for (ll i = 0; i < N; ++i) {
        cin >> S[i];
    }

    vector<ll> dp(N + 1, 0);
    dp[0] = 1;

    for (ll i = 0; i < N; ++i) {
        vector<ll> new_dp(N + 1, 0);
        for (ll j = 0; j <= i; ++j) {
            if (j > 0 && S[i] - S[i - j] < A) break;
            if (i - j > 0 && S[i] - S[i - j - 1] < B) continue;
            new_dp[j + 1] = (new_dp[j + 1] + dp[j]) % MOD;
        }
        for (ll j = i; j >= 0; --j) {
            new_dp[j] = (new_dp[j] + dp[j + 1]) % MOD;
        }
        dp = move(new_dp);
    }

    cout << (dp[N] - 1 + MOD) % MOD << '\n';

    return 0;
}
