#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    string S;
    cin >> N >> S;

    vector<vector<ll>> dp(N + 1, vector<ll>(1 << (2 * N), 0));
    dp[0][0] = 1;

    for (int i = 0; i < 2 * N; ++i) {
        for (int mask = 0; mask < (1 << (2 * N)); ++mask) {
            if (dp[i][mask] == 0) continue;
            for (int j = 0; j < 2 * N; ++j) {
                if (mask & (1 << j)) continue;
                int new_mask = mask | (1 << j);
                if (S[i] == S[j]) {
                    dp[i + 1][new_mask] += dp[i][mask];
                }
            }
        }
    }

    ll result = 0;
    for (int mask = 0; mask < (1 << (2 * N)); ++mask) {
        bool valid = true;
        for (int i = 0; i < N; ++i) {
            if (S[i] != S[2 * N - 1 - i]) continue;
            if ((mask & (1 << i)) != (mask & (1 << (2 * N - 1 - i)))) {
                valid = false;
                break;
            }
        }
        if (valid) {
            result += dp[2 * N][mask];
        }
    }

    cout << result << '\n';
    return 0;
}
