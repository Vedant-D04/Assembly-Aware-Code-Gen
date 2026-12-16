#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;
const int MAXN = 1e5 + 5;

int n, t;
vector<int> difficulties(MAXN);

int dp[MAXN];
int dp_prev[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> t;
    for (int i = 1; i <= n; ++i) {
        cin >> difficulties[i];
    }

    memset(dp, 0, sizeof(dp));
    dp[1] = 1;

    for (int i = 2; i <= n; ++i) {
        memset(dp_prev, 0, sizeof(dp_prev));
        for (int j = 1; j <= t + 1; ++j) {
            if (difficulties[i] >= difficulties[i - j]) {
                dp_prev[j] = (dp_prev[j] + dp[i - j]) % MOD;
            }
        }
        for (int j = 1; j <= t + 1; ++j) {
            dp[j] = (dp[j] + dp_prev[j]) % MOD;
        }
    }

    int result = 0;
    for (int i = 1; i <= t + 1; ++i) {
        result = (result + dp[i]) % MOD;
    }

    cout << result << '\n';
    return 0;
}
