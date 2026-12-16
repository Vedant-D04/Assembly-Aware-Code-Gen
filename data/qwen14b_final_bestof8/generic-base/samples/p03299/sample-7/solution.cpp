#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

ll power(ll x, ll y) {
    if (y == 0) return 1;
    ll p = power(x, y / 2);
    p = (p * p) % MOD;
    if (y % 2) p = (p * x) % MOD;
    return p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    vector<int> h(N);
    for (auto &x : h) cin >> x;
    
    vector<ll> dp(N + 1, 0);
    dp[0] = 1;
    
    for (int i = 1; i <= N; ++i) {
        int min_h = min(h[i-1], h[i]);
        if (min_h > 0) {
            dp[i] = (dp[i] + dp[i-1] * power(2, min_h - 1)) % MOD;
        }
    }
    
    cout << dp[N] << '\n';
    return 0;
}
