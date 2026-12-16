#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MOD = 1e9 + 7;
const int MAXN = 100000 + 5;

int n, t;
int d[MAXN];
ll dp[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> t;
    for (int i = 1; i <= n; ++i) {
        cin >> d[i];
    }

    dp[0] = 1;
    for (int i = 1; i <= n; ++i) {
        dp[i] = 0;
        for (int j = 0; j <= t && i - j >= 0; ++j) {
            if (d[i] >= d[i - j]) {
                dp[i] = (dp[i] + dp[i - j]) % MOD;
            }
        }
    }

    cout << dp[n] << '\n';

    return 0;
}
