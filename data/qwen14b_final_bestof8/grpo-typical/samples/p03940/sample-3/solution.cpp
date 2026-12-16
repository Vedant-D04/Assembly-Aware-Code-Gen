#include <iostream>
#include <vector>
#include <set>
#include <algorithm>

using namespace std;

typedef long long ll;

int main() {
    int n, e, t;
    cin >> n >> e >> t;
    vector<ll> x(n);
    for (int i = 0; i < n; ++i) cin >> x[i];

    vector<ll> dp(n + 1, LLONG_MAX);
    dp[0] = 0;

    set<pair<ll, int>> near, far;

    near.insert({0, 0});
    for (int i = 0; i < n; ++i) {
        while (!near.empty()) {
            auto [val, j] = *near.begin();
            if (2 * (x[i] - x[j]) >= t) {
                near.erase(near.begin());
                far.insert({dp[j] - x[j] - 2 * x[j], j});
            } else {
                dp[i + 1] = dp[j] - x[j] + x[i] + t;
                break;
            }
        }
        if (!far.empty()) {
            auto [val, j] = *far.begin();
            dp[i + 1] = min(dp[i + 1], val + 3 * x[i]);
        }
        near.insert({dp[i + 1] - x[i], i + 1});
    }

    cout << dp[n] + e - x[n - 1] << '\n';
}
