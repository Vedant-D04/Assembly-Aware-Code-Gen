#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;
const int MAXN = 100;

int a[MAXN];
int dp[MAXN + 1][256];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // Initialize dp array
    memset(dp, 0, sizeof(dp));
    dp[0][0] = 1;

    // Fill the dp table
    for (int i = 0; i < n; ++i) {
        for (int j = n; j > 0; --j) {
            for (int x = 0; x < 256; ++x) {
                dp[j][x ^ a[i]] = (dp[j][x ^ a[i]] + dp[j - 1][x]) % MOD;
            }
        }
    }

    // Sum up all valid sequences
    int result = 0;
    for (int j = 1; j <= n; ++j) {
        result = (result + dp[j][k]) % MOD;
    }

    cout << result << '\n';
    return 0;
}
