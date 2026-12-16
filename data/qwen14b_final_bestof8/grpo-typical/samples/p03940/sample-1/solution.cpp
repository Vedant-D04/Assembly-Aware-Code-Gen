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
    for(int i = 0; i < n; ++i) {
        cin >> x[i];
    }

    vector<ll> dp(n + 1, LLONG_MAX);
    dp[0] = 0;

    set<pair<ll, int>> near, far;

    for(int i = 0; i < n; ++i) {
        while(!near.empty()) {
            auto [val, j] = *near.begin();
            if(2 * (x[i] - x[j + 1]) >= t) {
                near.erase(near.begin());
                far.insert({dp[j] - x[j] - 2 * x[j + 1], j});
            } else {
                dp[i + 1] = min(dp[i + 1], dp[j] - x[j] + x[i] + t);
                break;
            }
        }
        if(!far.empty()) {
            auto [val, j] = *far.begin();
            dp[i + 1] = min(dp[i + 1], val + 3 * x[i]);
        }
        near.insert({dp[i + 1] - x[i], i});
    }

    cout << dp[n] + e - x[n] << '\n';
}
