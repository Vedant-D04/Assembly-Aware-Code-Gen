#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

vector<ll> dp(100001);
vector<int> difficulties;

ll count_ways(int n, int t) {
    dp[0] = 1;
    for (int i = 1; i <= n; ++i) {
        dp[i] = 0;
        for (int j = max(0, i - t); j < i; ++j) {
            if (difficulties[j] > difficulties[i - 1]) {
                dp[i] = (dp[i] + dp[j]) % MOD;
            }
        }
    }
    return dp[n];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, t;
    cin >> n >> t;
    difficulties.resize(n);
    for (int i = 0; i < n; ++i) {
        cin >> difficulties[i];
    }

    cout << count_ways(n, t) << "\n";

    return 0;
}
