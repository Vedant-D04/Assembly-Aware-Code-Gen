#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 18;
const int MOD = 1e9 + 7;

ll dp[1 << MAXN][MAXN + 1];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string S;
    cin >> N >> S;

    int len = 2 * N;

    // Initialize the DP table
    memset(dp, 0, sizeof(dp));
    dp[0][0] = 1;

    // Fill the DP table
    for (int mask = 0; mask < (1 << len); ++mask) {
        for (int i = 0; i < len; ++i) {
            if (mask & (1 << i)) {
                // If the i-th character is colored red
                if (i >= N && S[i] == S[len - 1 - i]) {
                    dp[mask][i - N + 1] = (dp[mask][i - N + 1] + dp[mask ^ (1 << i)][i]) % MOD;
                }
            } else {
                // If the i-th character is colored blue
                dp[mask][i + 1] = (dp[mask][i + 1] + dp[mask][i]) % MOD;
            }
        }
    }

    // The result is the number of ways to color the string such that
    // the red substring is equal to the reverse of the blue substring
    ll result = 0;
    for (int mask = 0; mask < (1 << len); ++mask) {
        if (__builtin_popcount(mask) == N) {
            result = (result + dp[mask][N]) % MOD;
        }
    }

    cout << result << '\n';

    return 0;
}
