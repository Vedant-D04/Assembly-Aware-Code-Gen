#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, e, t;
    cin >> n >> e >> t;
    
    vector<ll> x(n);
    for(int i = 0; i < n; ++i){
        cin >> x[i];
    }

    vector<ll> dp(n, LLONG_MAX);
    dp[0] = 0;

    for(int i = 1; i < n; ++i){
        auto it = lower_bound(dp.begin(), dp.end(), 2LL * (x[i] - x[0]) - t);
        if(it != dp.end()){
            int j = it - dp.begin();
            if(2LL * (x[i] - x[j + 1]) >= t){
                dp[i] = min(dp[i], dp[j] + x[i] + t);
            } else {
                dp[i] = dp[j] - x[j] + x[i] + t;
            }
        }
        for(int j = 0; j < i; ++j){
            if(2LL * (x[i] - x[j + 1]) >= t){
                dp[i] = min(dp[i], dp[j] + x[i] + t);
            } else {
                dp[i] = min(dp[i], dp[j] - x[j] + x[i] + t);
            }
        }
    }
    cout << dp[n - 1] + e - x[n - 1] << '\n';
}
