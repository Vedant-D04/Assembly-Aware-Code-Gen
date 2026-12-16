#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> v(n), c(n);
    for (int i = 0; i < n; ++i) {
        cin >> v[i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> c[i];
    }

    int dp[1 << n] = {};
    for (int mask = 1; mask < (1 << n); ++mask) {
        int sum_v = 0, sum_c = 0;
        for (int j = 0; j < n; ++j) {
            if (mask & (1 << j)) {
                sum_v += v[j];
                sum_c += c[j];
            }
        }
        dp[mask] = max(dp[mask], sum_v - sum_c);
    }

    int result = 0;
    for (int mask = 1; mask < (1 << n); ++mask) {
        result = max(result, dp[mask]);
    }

    cout << result << '\n';
    return 0;
}
