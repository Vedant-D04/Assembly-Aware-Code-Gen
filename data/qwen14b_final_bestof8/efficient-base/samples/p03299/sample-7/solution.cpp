#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

ll power(ll x, ll y) {
    if (y == 0) return 1;
    ll p = power(x, y / 2);
    p = (p * p) % MOD;
    if (y & 1) p = (p * x) % MOD;
    return p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> h(N);
    for (auto &x : h) cin >> x;

    vector<vector<ll>> dp(N, vector<ll>(max(h) + 1, 0));
    dp[0][h[0]] = 1;

    for (int i = 1; i < N; ++i) {
        for (int j = 0; j <= h[i]; ++j) {
            for (int k = 0; k <= h[i - 1]; ++k) {
                int overlap = min(j, k);
                ll ways = (dp[i - 1][k] * power(2, h[i] - j)) % MOD;
                if (overlap > 0) {
                    ways = (ways * power(3, overlap - 1)) % MOD;
                }
                dp[i][j] = (dp[i][j] + ways) % MOD;
            }
        }
    }

    ll result = 0;
    for (int j = 0; j <= h[N - 1]; ++j) {
        result = (result + dp[N - 1][j]) % MOD;
    }

    cout << result << '\n';
    return 0;
}
