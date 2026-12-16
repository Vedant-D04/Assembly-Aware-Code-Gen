#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    
    int n; ll e, t;
    cin >> n >> e >> t;
    
    vector<ll> x(n);
    for(int i = 0; i < n; ++i) cin >> x[i];
    
    vector<ll> dp(n + 1, LLONG_MAX);
    dp[0] = 0;
    
    for(int i = 0; i < n; ++i) {
        for(int j = 0; j <= i; ++j) {
            if (2 * (x[i] - x[j]) >= t) {
                dp[i + 1] = min(dp[i + 1], dp[j] - x[j] + x[i] + t);
            } else {
                dp[i + 1] = min(dp[i + 1], dp[j] - x[j] + x[i] + t);
                break;
            }
        }
    }
    
    cout << dp[n] + e - x[n] << '\n';
}
