#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n, e, t;
    cin >> n >> e >> t;
    ll x[n + 1];
    for (int i = 1; i <= n; ++i) cin >> x[i];

    ll dp[n + 1];
    for (int i = 0; i <= n; ++i) dp[i] = LLONG_MAX;
    dp[0] = 0;

    ll near[n + 1], near_size = 0;
    ll far[n + 1], far_size = 0;

    near[near_size++] = 0;

    for (int i = 1; i <= n; ++i) {
        while (near_size > 0) {
            int j = near[0];
            if (2 * (x[i] - x[j + 1]) >= t) {
                for (int k = 0; k < near_size - 1; ++k) near[k] = near[k + 1];
                --near_size;
                far[far_size++] = dp[j] - x[j] - 2 * x[j + 1];
            } else {
                dp[i] = dp[j] - x[j] + x[i] + t;
                break;
            }
        }
        if (far_size > 0) {
            int j = far[0];
            dp[i] = min(dp[i], far[j] + 3 * x[i]);
        }
        near[near_size++] = dp[i] - x[i];
    }

    cout << dp[n] + e - x[n] << '\n';
}
