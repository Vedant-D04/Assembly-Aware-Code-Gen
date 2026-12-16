#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

ll modpow(ll base, ll exp, ll mod) {
    ll result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1)
            result = (result * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> h(N);
    for (int i = 0; i < N; ++i) {
        cin >> h[i];
    }

    vector<ll> dp(101, 0);
    dp[0] = 1;

    for (int i = 0; i < N; ++i) {
        vector<ll> new_dp(101, 0);
        for (int j = 0; j <= h[i]; ++j) {
            for (int k = 0; k <= h[i]; ++k) {
                if (j + k >= 2) {
                    new_dp[j] = (new_dp[j] + dp[k]) % MOD;
                }
            }
        }
        dp = move(new_dp);
    }

    ll result = 0;
    for (int i = 0; i <= h[N - 1]; ++i) {
        result = (result + dp[i]) % MOD;
    }

    cout << result << '\n';
    return 0;
}
