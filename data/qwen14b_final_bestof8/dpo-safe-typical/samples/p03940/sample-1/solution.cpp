#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    ll e, t;
    cin >> n >> e >> t;
    vector<ll> x(n);
    for(int i = 0; i < n; ++i) cin >> x[i];
    
    vector<ll> dp(n + 1, LLONG_MAX);
    dp[0] = 0;
    
    for(int i = 1; i <= n; ++i) {
        ll min_val = LLONG_MAX;
        for(int j = 0; j < i; ++j) {
            ll cost = dp[j] + abs(x[i] - x[j]) + t;
            if(cost < min_val) min_val = cost;
        }
        dp[i] = min_val;
    }
    
    cout << dp[n] + e - x[n] << "\n";
}
