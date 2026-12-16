#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

const ll INF = (ll)1e18 + 1;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, e, t;
    cin >> n >> e >> t;

    ll x[n + 1];
    for (int i = 1; i <= n; ++i) {
        cin >> x[i];
    }

    ll dp[n + 1];
    for (int i = 1; i <= n; ++i) {
        dp[i] = INF;
    }
    dp[0] = 0;

    ll near[100001], near_size = 0;
    ll far[100001], far_size = 0;

    for (int i = 1; i <= n; ++i) {
        while (near_size > 0) {
            ll val = near[0], j = near[1];
            if (2 * (x[i] - x[j + 1]) >= t) {
                memmove(&near[0], &near[2], sizeof(ll) * (near_size - 1));
                near_size--;
                far[near_size * 2] = dp[j] - x[j] - 2 * x[j + 1];
                far[near_size * 2 + 1] = j;
                near_size++;
            } else {
                dp[i] = min(dp[i], dp[j] - x[j] + x[i] + t);
                break;
            }
        }
        if (far_size > 0) {
            ll val = far[0], j = far[1];
            dp[i] = min(dp[i], val + 3 * x[i]);
        }
        near[near_size * 2] = dp[i] - x[i];
        near[near_size * 2 + 1] = i;
        near_size++;
    }

    sort(far, far + far_size * 2);
    sort(near, near + near_size * 2);

    cout << dp[n] + e - x[n] << '\n';

    return 0;
}
